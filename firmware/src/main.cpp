#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <vector>
#include "driver/i2s.h"
#include "pins.h"

struct WavHeader {
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint16_t bitsPerSample;
    uint32_t dataSize;
};

static bool pcaOk = false;
static bool dacOk = false;
static bool sdOk = false;

static std::vector<String> playlist;
static int currentTrack = 0;
static File audioFile;
static WavHeader wavInfo = {};
static bool isPlaying = false;
static bool shuffleOn = false;
static bool repeatOn = false;
static int eqPreset = 0;
static int volumeLevel = 70;
static uint16_t lastButtons = 0xFFFF;
static unsigned long lastBatLog = 0;

static uint8_t pcmBuf[512];
static int32_t outBuf[512];

static bool i2cProbe(uint8_t addr) {
    Wire.beginTransmission(addr);
    return (Wire.endTransmission() == 0);
}

static uint16_t readButtons() {
    Wire.beginTransmission(I2C_ADDR_PCA9555);
    Wire.write(PCA9555_REG_INPUT_0);
    if (Wire.endTransmission(false) != 0) return 0xFFFF;
    if (Wire.requestFrom((int)I2C_ADDR_PCA9555, 2) != 2) return 0xFFFF;
    uint8_t lo = Wire.read();
    uint8_t hi = Wire.read();
    return (uint16_t)(lo | (hi << 8));
}

static float readBatteryVoltage() {
    uint32_t mv = analogReadMilliVolts(PIN_BAT_ADC);
    return (mv * 2.0f) / 1000.0f;
}

static int voltageToPercent(float v) {
    if (v >= 4.20f) return 100;
    if (v <= 3.30f) return 0;
    return (int)((v - 3.30f) / 0.90f * 100.0f);
}

static void initI2SSlave() {
    i2s_config_t cfg = {};
    cfg.mode = (i2s_mode_t)(I2S_MODE_SLAVE | I2S_MODE_TX);
    cfg.sample_rate = 44100;
    cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;
    cfg.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
    cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
    cfg.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
    cfg.dma_buf_count = 8;
    cfg.dma_buf_len = 256;
    cfg.use_apll = false;
    cfg.tx_desc_auto_clear = true;

    i2s_pin_config_t pins = {};
    pins.mck_io_num = I2S_PIN_NO_CHANGE;
    pins.bck_io_num = PIN_I2S_BCLK;
    pins.ws_io_num = PIN_I2S_LRCK;
    pins.data_out_num = PIN_I2S_DOUT;
    pins.data_in_num = I2S_PIN_NO_CHANGE;

    i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr);
    i2s_set_pin(I2S_NUM_0, &pins);
}

static bool parseWavHeader(File &f, WavHeader &info) {
    uint8_t h[44];
    f.seek(0);
    if (f.read(h, 44) != 44) return false;
    if (memcmp(h, "RIFF", 4) != 0 || memcmp(h + 8, "WAVE", 4) != 0) return false;
    info.audioFormat = h[20] | (h[21] << 8);
    info.numChannels = h[22] | (h[23] << 8);
    info.sampleRate = h[24] | (h[25] << 8) | (h[26] << 16) | (h[27] << 24);
    info.bitsPerSample = h[34] | (h[35] << 8);
    info.dataSize = h[40] | (h[41] << 8) | (h[42] << 16) | (h[43] << 24);
    return (info.audioFormat == 1 && info.numChannels >= 1 && info.numChannels <= 2);
}

static void scanTracks(File dir) {
    while (File entry = dir.openNextFile()) {
        if (!entry.isDirectory()) {
            String path = entry.name();
            String lower = path;
            lower.toLowerCase();
            if (lower.endsWith(".wav")) {
                if (!path.startsWith("/")) path = "/" + path;
                playlist.push_back(path);
            }
        }
        entry.close();
    }
    Serial.printf("[SD] loaded %d wav track(s)\n", (int)playlist.size());
}

static bool openTrack(int idx) {
    if (playlist.empty()) return false;
    if (audioFile) audioFile.close();
    currentTrack = (idx + (int)playlist.size()) % (int)playlist.size();
    audioFile = SD.open(playlist[currentTrack]);
    if (!audioFile) return false;
    if (!parseWavHeader(audioFile, wavInfo)) {
        audioFile.close();
        return false;
    }
    Serial.printf("[PLAY] %s (%lu Hz, %u-bit, %u ch)\n",
                  playlist[currentTrack].c_str(),
                  (unsigned long)wavInfo.sampleRate,
                  wavInfo.bitsPerSample,
                  wavInfo.numChannels);
    return true;
}

static void nextTrack() {
    if (playlist.empty()) return;
    if (shuffleOn && playlist.size() > 1) {
        int pick = currentTrack;
        while (pick == currentTrack) pick = random(0, (int)playlist.size());
        openTrack(pick);
    } else {
        openTrack(currentTrack + 1);
    }
}

static void prevTrack() {
    if (playlist.empty()) return;
    openTrack(currentTrack - 1);
}

static void streamAudioChunk() {
    if (!isPlaying || !audioFile) return;

    int bytesRead = audioFile.read(pcmBuf, sizeof(pcmBuf));
    if (bytesRead <= 0) {
        if (repeatOn) {
            openTrack(currentTrack);
        } else {
            nextTrack();
        }
        return;
    }

    float gain = volumeLevel / 100.0f;
    size_t outCount = 0;

    if (wavInfo.bitsPerSample == 16 && wavInfo.numChannels == 2) {
        int frames = bytesRead / 4;
        for (int i = 0; i < frames; i++) {
            int16_t l = (int16_t)(pcmBuf[i * 4] | (pcmBuf[i * 4 + 1] << 8));
            int16_t r = (int16_t)(pcmBuf[i * 4 + 2] | (pcmBuf[i * 4 + 3] << 8));
            outBuf[outCount++] = (int32_t)(l * gain) << 16;
            outBuf[outCount++] = (int32_t)(r * gain) << 16;
        }
    } else if (wavInfo.bitsPerSample == 16 && wavInfo.numChannels == 1) {
        int frames = bytesRead / 2;
        for (int i = 0; i < frames && outCount + 1 < 512; i++) {
            int16_t s = (int16_t)(pcmBuf[i * 2] | (pcmBuf[i * 2 + 1] << 8));
            int32_t v = (int32_t)(s * gain) << 16;
            outBuf[outCount++] = v;
            outBuf[outCount++] = v;
        }
    } else if (wavInfo.bitsPerSample == 32 && wavInfo.numChannels == 2) {
        int frames = bytesRead / 8;
        for (int i = 0; i < frames && outCount + 1 < 512; i++) {
            int32_t l;
            int32_t r;
            memcpy(&l, &pcmBuf[i * 8], 4);
            memcpy(&r, &pcmBuf[i * 8 + 4], 4);
            outBuf[outCount++] = (int32_t)(l * gain);
            outBuf[outCount++] = (int32_t)(r * gain);
        }
    }

    if (outCount > 0) {
        size_t written = 0;
        i2s_write(I2S_NUM_0, outBuf, outCount * sizeof(int32_t), &written, 0);
    }
}

static void handleButtons() {
    uint16_t cur = readButtons();
    uint16_t changed = cur ^ lastButtons;
    if (!changed) return;

    auto pressed = [&](uint16_t mask) {
        return (changed & mask) && ((cur & mask) == 0);
    };

    if (pressed(BTN_PLAY) || pressed(BTN_CENTER)) {
        if (!audioFile && !playlist.empty()) openTrack(currentTrack);
        isPlaying = !isPlaying;
        Serial.printf("[STATE] %s\n", isPlaying ? "PLAYING" : "PAUSED");
    }
    if (pressed(BTN_SKIP) || pressed(BTN_RIGHT)) {
        nextTrack();
        isPlaying = true;
    }
    if (pressed(BTN_PREV) || pressed(BTN_LEFT)) {
        prevTrack();
        isPlaying = true;
    }
    if (pressed(BTN_VOLU) || pressed(BTN_UP)) {
        volumeLevel = min(100, volumeLevel + 5);
        Serial.printf("[VOL] %d%%\n", volumeLevel);
    }
    if (pressed(BTN_VOLD) || pressed(BTN_DOWN)) {
        volumeLevel = max(0, volumeLevel - 5);
        Serial.printf("[VOL] %d%%\n", volumeLevel);
    }
    if (changed & SW_SHUFFLE) {
        shuffleOn = ((cur & SW_SHUFFLE) == 0);
        Serial.printf("[MODE] shuffle=%d\n", shuffleOn ? 1 : 0);
    }
    if (changed & SW_REPEAT) {
        repeatOn = ((cur & SW_REPEAT) == 0);
        Serial.printf("[MODE] repeat=%d\n", repeatOn ? 1 : 0);
    }
    if (pressed(BTN_EQ)) {
        eqPreset = (eqPreset + 1) % 4;
        Serial.printf("[EQ] preset=%d\n", eqPreset);
    }
    if (pressed(BTN_BACK)) {
        Serial.println("[UI] back");
    }

    lastButtons = cur;
}

void setup() {
    Serial.begin(115200);
    delay(400);

    WiFi.mode(WIFI_OFF);
    btStop();
    randomSeed(esp_random());

    pinMode(PIN_DAC_RST_INVERTED, OUTPUT);
    digitalWrite(PIN_DAC_RST_INVERTED, HIGH);
    delay(10);
    digitalWrite(PIN_DAC_RST_INVERTED, LOW);
    delay(10);

    pinMode(PIN_DAC_INT, INPUT);
    pinMode(PIN_UI_INT, INPUT_PULLUP);
    pinMode(PIN_SD_DET, INPUT_PULLUP);

    pinMode(PIN_DISP_BL, OUTPUT);
    digitalWrite(PIN_DISP_BL, HIGH);
    pinMode(PIN_DISP_RST, OUTPUT);
    digitalWrite(PIN_DISP_RST, HIGH);
    pinMode(PIN_DISP_CS, OUTPUT);
    digitalWrite(PIN_DISP_CS, HIGH);
    pinMode(PIN_DISP_DC, OUTPUT);

    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 100000);
    pcaOk = i2cProbe(I2C_ADDR_PCA9555);
    dacOk = i2cProbe(I2C_ADDR_CS43131);

    Serial.println("\n=== AeroStream ===");
    Serial.printf("[I2C] PCA9555 (0x20): %s\n", pcaOk ? "OK" : "MISSING");
    Serial.printf("[I2C] CS43131 (0x30): %s\n", dacOk ? "OK" : "MISSING");

    initI2SSlave();

    SPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
    if (SD.begin(PIN_SD_CS, SPI, 4000000)) {
        sdOk = true;
        File root = SD.open("/");
        if (root) scanTracks(root);
        if (!playlist.empty()) {
            openTrack(0);
            isPlaying = true;
        }
    }

    analogReadResolution(12);
    float v = readBatteryVoltage();
    Serial.printf("[PWR] %.2fV (%d%%)\n", v, voltageToPercent(v));
}

void loop() {
    if (pcaOk) handleButtons();
    if (sdOk) streamAudioChunk();

    if (millis() - lastBatLog >= 10000) {
        lastBatLog = millis();
        float v = readBatteryVoltage();
        Serial.printf("[STATUS] %.2fV (%d%%) vol=%d%% play=%d track=%d/%d\n",
                      v, voltageToPercent(v), volumeLevel, isPlaying ? 1 : 0,
                      playlist.empty() ? 0 : currentTrack + 1, (int)playlist.size());
    }
}

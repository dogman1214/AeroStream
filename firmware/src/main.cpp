#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include "driver/i2s.h"
#include "pins.h"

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
    // 100k / 100k voltage divider on VSYS -> multiply measured mV by 2
    uint32_t mv = analogReadMilliVolts(PIN_BAT_ADC);
    return (mv * 2.0f) / 1000.0f;
}

static void initI2SSlave() {
    // CS43131 (U5) runs as I2S MASTER with its 22.5792 MHz crystal (Y1).
    // ESP32-S3 operates in I2S SLAVE TX mode to avoid clock-domain jitter.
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
    pins.ws_io_num  = PIN_I2S_LRCK;
    pins.data_out_num = PIN_I2S_DOUT;
    pins.data_in_num  = I2S_PIN_NO_CHANGE;

    i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr);
    i2s_set_pin(I2S_NUM_0, &pins);
}

static void listAudioFiles(File dir) {
    int count = 0;
    while (File entry = dir.openNextFile()) {
        if (!entry.isDirectory()) {
            String name = entry.name();
            name.toLowerCase();
            if (name.endsWith(".wav") || name.endsWith(".mp3") || name.endsWith(".flac")) {
                Serial.printf("  [TRACK] %s (%u bytes)\n", entry.name(), (unsigned)entry.size());
                count++;
            }
        }
        entry.close();
    }
    Serial.printf("[SD] Found %d audio file(s).\n", count);
}

static bool pcaOk = false;
static bool dacOk = false;
static bool sdOk  = false;
static uint16_t lastButtons = 0xFFFF;
static unsigned long lastBatLog = 0;

void setup() {
    Serial.begin(115200);
    delay(400);

    // Keep RF completely off (ESP32-S3-WROOM-1U with no external antenna + ultra-low audio noise)
    WiFi.mode(WIFI_OFF);
    btStop();

    Serial.println("\n=== AeroStream DAP Bring-Up Firmware ===");

    // Release CS43131 reset (pulse reset via inverting MOSFET Q2)
    pinMode(PIN_DAC_RST_INVERTED, OUTPUT);
    digitalWrite(PIN_DAC_RST_INVERTED, HIGH); // Assert *RESET LOW
    delay(10);
    digitalWrite(PIN_DAC_RST_INVERTED, LOW);  // Release *RESET (pulled up by R6 to +1V8)
    delay(10);

    pinMode(PIN_DAC_INT, INPUT);
    pinMode(PIN_UI_INT, INPUT_PULLUP);
    pinMode(PIN_SD_DET, INPUT_PULLUP);

    // Display backlight control (NV3007 SPI pins ready in pins.h)
    pinMode(PIN_DISP_BL, OUTPUT);
    digitalWrite(PIN_DISP_BL, HIGH);
    pinMode(PIN_DISP_RST, OUTPUT);
    digitalWrite(PIN_DISP_RST, HIGH);
    pinMode(PIN_DISP_CS, OUTPUT);
    digitalWrite(PIN_DISP_CS, HIGH);
    pinMode(PIN_DISP_DC, OUTPUT);

    // I2C bring-up check
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 100000);
    pcaOk = i2cProbe(I2C_ADDR_PCA9555);
    dacOk = i2cProbe(I2C_ADDR_CS43131);
    Serial.printf("[I2C] PCA9555 (0x20): %s\n", pcaOk ? "OK" : "NOT FOUND");
    Serial.printf("[I2C] CS43131 (0x30): %s\n", dacOk ? "OK" : "NOT FOUND");

    // I2S slave setup for CS43131 master clock domain
    initI2SSlave();
    Serial.println("[I2S] Configured as SLAVE TX (waiting for CS43131 master clocks)");

    // MicroSD SPI bring-up
    SPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
    if (SD.begin(PIN_SD_CS, SPI, 4000000)) {
        sdOk = true;
        Serial.println("[SD] Mounted OK");
        File root = SD.open("/");
        if (root) listAudioFiles(root);
    } else {
        Serial.println("[SD] No card or mount failed");
    }

    // Battery ADC setup
    analogReadResolution(12);
    Serial.printf("[PWR] VSYS = %.2f V\n", readBatteryVoltage());
    Serial.println("[UI] Listening for button/toggle presses...\n");
}

static void checkButtonEvent(uint16_t changed, uint16_t cur, uint16_t mask, const char *label) {
    if (changed & mask) {
        bool pressed = ((cur & mask) == 0);
        Serial.printf("[UI] %-8s %s\n", label, pressed ? "PRESSED" : "RELEASED");
    }
}

void loop() {
    if (pcaOk) {
        uint16_t cur = readButtons();
        uint16_t changed = cur ^ lastButtons;
        if (changed) {
            checkButtonEvent(changed, cur, BTN_UP,     "UP");
            checkButtonEvent(changed, cur, BTN_DOWN,   "DOWN");
            checkButtonEvent(changed, cur, BTN_LEFT,   "LEFT");
            checkButtonEvent(changed, cur, BTN_RIGHT,  "RIGHT");
            checkButtonEvent(changed, cur, BTN_CENTER, "CENTER");
            checkButtonEvent(changed, cur, BTN_PREV,   "PREV");
            checkButtonEvent(changed, cur, BTN_PLAY,   "PLAY");
            checkButtonEvent(changed, cur, BTN_SKIP,   "SKIP");
            checkButtonEvent(changed, cur, BTN_VOLU,   "VOL+");
            checkButtonEvent(changed, cur, BTN_VOLD,   "VOL-");
            checkButtonEvent(changed, cur, SW_SHUFFLE, "SHUFFLE");
            checkButtonEvent(changed, cur, SW_REPEAT,  "REPEAT");
            checkButtonEvent(changed, cur, BTN_EQ,     "EQ");
            checkButtonEvent(changed, cur, BTN_BACK,   "BACK");
            lastButtons = cur;
        }
    }

    if (millis() - lastBatLog >= 10000) {
        lastBatLog = millis();
        Serial.printf("[PWR] VSYS = %.2f V | SD_DET = %d | DAC = %s\n",
                      readBatteryVoltage(), digitalRead(PIN_SD_DET), dacOk ? "OK" : "ERR");
    }

    delay(10);
}

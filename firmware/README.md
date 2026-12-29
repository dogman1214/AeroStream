# AeroStream Firmware (Bring-Up Starter)

Minimal PlatformIO / Arduino firmware for the **AeroStream** ESP32-S3 + CS43131 DAP, using the exact GPIO and I2C mapping verified against `PCB/AeroStream/AeroStream.kicad_pcb`.

## What this firmware currently does
- Disables Wi-Fi and Bluetooth immediately (ultra-low noise floor + safe operation for `ESP32-S3-WROOM-1U` without an external antenna).
- Pulses and releases **CS43131 (`U5`)** hardware reset through inverting MOSFET **`Q2` (`IO5`)**.
- Probes **`PCA9555PW` (`0x20`)** and **`CS43131` (`0x30`)** over I2C (`SDA=18`, `SCL=17`).
- Configures **I2S in SLAVE TX mode** (`BCLK=14`, `LRCK=16`, `DOUT=15`) so the CS43131 drives the audio clock domain from its dedicated `22.5792 MHz` crystal (`Y1`).
- Mounts the **MicroSD card (`J3`)** over SPI (`CS=10`, `MOSI=11`, `SCK=12`, `MISO=13`, `DET=4`) and lists `.wav` / `.mp3` / `.flac` tracks.
- Polls all **14 UI buttons & toggles** via `PCA9555PW` and logs events over USB Serial.
- Monitors battery voltage via **`BAT_ADC` (`IO1`)** (`100k/100k` divider on `VSYS`).
- Defines all **NV3007 2.79" IPS (`J5`)** display SPI pins (`SCK=38`, `MOSI=39`, `CS=40`, `DC=41`, `RST=42`, `BL=21`).

## Planned next steps (after PCB arrival)
1. Add full CS43131 I2C register initialization (volume, Class-H mode, PCM/DSD switching, filter selection).
2. Add NV3007 display driver init & minimalist now-playing UI.
3. Add lossless audio decoder loop (WAV/FLAC/MP3) streaming into the I2S slave DMA buffer.

## Build & Flash
Open `firmware/` in VS Code with **PlatformIO**, then run:
```bash
pio run -t upload
pio device monitor
```

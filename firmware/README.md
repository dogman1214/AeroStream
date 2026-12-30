# AeroStream Firmware

PlatformIO + Arduino firmware for the ESP32-S3-WROOM-1U-N16R8.

## What it does
- Turns off WiFi and BT on boot (no external antenna on the 1U, keeps audio noise down)
- Resets the CS43131 through Q2 (IO5) and checks `PCA9555` (`0x20`) and `CS43131` (`0x30`) on I2C
- Sets up I2S in slave TX mode so the CS43131 clocks audio from its 22.5792 MHz crystal
- Scans the microSD card for `.wav` files, parses the header, and streams 16-bit/32-bit PCM audio over I2S
- Handles all 14 buttons and toggles over I2C (play/pause, prev/skip, volume, shuffle, repeat, EQ preset cycle, back)
- Reads battery voltage on IO1 (100k/100k divider) and prints status to Serial

## Flashing
Open `firmware/` in VS Code with PlatformIO and run:
```bash
pio run -t upload
pio device monitor
```

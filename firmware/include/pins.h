#pragma once
#include <stdint.h>

// ============================================================
// AeroStream Hardware Pinout (verified against AeroStream.kicad_pcb)
// MCU: ESP32-S3-WROOM-1U-N16R8 (RF/Wi-Fi/BLE disabled in firmware)
// ============================================================

// --- Power & Battery Monitoring ---
constexpr int PIN_BAT_ADC = 1;       // IO1  (U1.39) <- 100k/100k divider from VSYS

// --- I2C Control Bus (U7 TXS0102 level-shifted to 1.8V for CS43131) ---
constexpr int PIN_I2C_SDA = 18;      // IO18 (U1.11)
constexpr int PIN_I2C_SCL = 17;      // IO17 (U1.10)
constexpr uint8_t I2C_ADDR_CS43131 = 0x30; // U5 (ADR = GND -> 7-bit 0x30 / 8-bit write 0x60)
constexpr uint8_t I2C_ADDR_PCA9555 = 0x20; // U8 (A0=A1=A2=GND)

// --- Audio DAC (CS43131-CNZR, U5, via U6 TXU0304 level shifter) ---
// CS43131 runs as I2S MASTER clocked by 22.5792 MHz crystal Y1 (44.1 kHz family).
constexpr int PIN_I2S_BCLK = 14;     // IO14 (U1.22) <- /I2S_SCLK (from DAC master)
constexpr int PIN_I2S_LRCK = 16;     // IO16 (U1.9)  <- /I2S_LRCK (from DAC master)
constexpr int PIN_I2S_DOUT = 15;     // IO15 (U1.8)  -> /I2S_SDIN (to DAC SDIN1)
constexpr int PIN_DAC_INT  = 6;      // IO6  (U1.6)  <- /DAC_INT  (active-low)
// Q2 (BSS138) is inverting: HIGH pulls U5 *RESET LOW (in reset); LOW releases via R6 (47k -> +1V8).
constexpr int PIN_DAC_RST_INVERTED = 5; // IO5 (U1.5) -> Q2 gate

// --- MicroSD Slot (J3 Molex 104031-0811, SPI mode) ---
constexpr int PIN_SD_CS   = 10;      // IO10 (U1.18) -> DAT3/CD
constexpr int PIN_SD_MOSI = 11;      // IO11 (U1.19) -> CMD
constexpr int PIN_SD_SCK  = 12;      // IO12 (U1.20) -> CLK
constexpr int PIN_SD_MISO = 13;      // IO13 (U1.21) <- DAT0
constexpr int PIN_SD_DET  = 4;       // IO4  (U1.4)  <- card detect switch

// --- Display (2.79" 142x428 NV3007 IPS, J5 1x08 vertical socket) ---
constexpr int PIN_DISP_SCK  = 38;    // IO38 (U1.31) -> J5.3
constexpr int PIN_DISP_MOSI = 39;    // IO39 (U1.32) -> J5.4
constexpr int PIN_DISP_CS   = 40;    // IO40 (U1.33) -> J5.7
constexpr int PIN_DISP_DC   = 41;    // IO41 (U1.34) -> J5.6
constexpr int PIN_DISP_RST  = 42;    // IO42 (U1.35) -> J5.5
constexpr int PIN_DISP_BL   = 21;    // IO21 (U1.23) -> J5.8 (backlight PWM)

// --- UI IO Expander (PCA9555PW, U8) ---
constexpr int PIN_UI_INT = 2;        // IO2  (U1.38) <- U8 INT# (active-low)

// PCA9555 Port 0 (reg 0x00) bit positions (active-low buttons to GND)
constexpr uint16_t BTN_UP      = (1u << 0);  // P0_0 (U8.4)
constexpr uint16_t BTN_DOWN    = (1u << 1);  // P0_1 (U8.5)
constexpr uint16_t BTN_LEFT    = (1u << 2);  // P0_2 (U8.6)
constexpr uint16_t BTN_RIGHT   = (1u << 3);  // P0_3 (U8.7)
constexpr uint16_t BTN_CENTER  = (1u << 4);  // P0_4 (U8.8)
constexpr uint16_t BTN_PREV    = (1u << 5);  // P0_5 (U8.9)
constexpr uint16_t BTN_PLAY    = (1u << 6);  // P0_6 (U8.10)
constexpr uint16_t BTN_SKIP    = (1u << 7);  // P0_7 (U8.11)

// PCA9555 Port 1 (reg 0x01) bit positions (active-low buttons/toggles to GND)
constexpr uint16_t BTN_VOLU    = (1u << 8);  // P1_0 (U8.13)
constexpr uint16_t BTN_VOLD    = (1u << 9);  // P1_1 (U8.14)
constexpr uint16_t SW_SHUFFLE  = (1u << 10); // P1_2 (U8.15)
constexpr uint16_t SW_REPEAT   = (1u << 11); // P1_3 (U8.16)
constexpr uint16_t BTN_EQ      = (1u << 12); // P1_4 (U8.17)
constexpr uint16_t BTN_BACK    = (1u << 13); // P1_5 (U8.18)

// PCA9555 register addresses
constexpr uint8_t PCA9555_REG_INPUT_0  = 0x00;
constexpr uint8_t PCA9555_REG_CONFIG_0 = 0x06; // 1 = input (default), 0 = output

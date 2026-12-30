#pragma once
#include <stdint.h>

constexpr int PIN_BAT_ADC = 1;

constexpr int PIN_I2C_SDA = 18;
constexpr int PIN_I2C_SCL = 17;
constexpr uint8_t I2C_ADDR_CS43131 = 0x30;
constexpr uint8_t I2C_ADDR_PCA9555 = 0x20;

constexpr int PIN_I2S_BCLK = 14;
constexpr int PIN_I2S_LRCK = 16;
constexpr int PIN_I2S_DOUT = 15;
constexpr int PIN_DAC_INT  = 6;
constexpr int PIN_DAC_RST_INVERTED = 5;

constexpr int PIN_SD_CS   = 10;
constexpr int PIN_SD_MOSI = 11;
constexpr int PIN_SD_SCK  = 12;
constexpr int PIN_SD_MISO = 13;
constexpr int PIN_SD_DET  = 4;

constexpr int PIN_DISP_SCK  = 38;
constexpr int PIN_DISP_MOSI = 39;
constexpr int PIN_DISP_CS   = 40;
constexpr int PIN_DISP_DC   = 41;
constexpr int PIN_DISP_RST  = 42;
constexpr int PIN_DISP_BL   = 21;

constexpr int PIN_UI_INT = 2;

constexpr uint16_t BTN_UP      = (1u << 0);
constexpr uint16_t BTN_DOWN    = (1u << 1);
constexpr uint16_t BTN_LEFT    = (1u << 2);
constexpr uint16_t BTN_RIGHT   = (1u << 3);
constexpr uint16_t BTN_CENTER  = (1u << 4);
constexpr uint16_t BTN_PREV    = (1u << 5);
constexpr uint16_t BTN_PLAY    = (1u << 6);
constexpr uint16_t BTN_SKIP    = (1u << 7);

constexpr uint16_t BTN_VOLU    = (1u << 8);
constexpr uint16_t BTN_VOLD    = (1u << 9);
constexpr uint16_t SW_SHUFFLE  = (1u << 10);
constexpr uint16_t SW_REPEAT   = (1u << 11);
constexpr uint16_t BTN_EQ      = (1u << 12);
constexpr uint16_t BTN_BACK    = (1u << 13);

constexpr uint8_t PCA9555_REG_INPUT_0  = 0x00;
constexpr uint8_t PCA9555_REG_CONFIG_0 = 0x06;

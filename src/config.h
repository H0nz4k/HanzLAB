#pragma once

#include <Arduino.h>

#ifndef FW_VERSION
#define FW_VERSION "0.1.2"
#endif

#ifndef FW_NAME
#define FW_NAME "HanzLAB26"
#endif

constexpr uint8_t LCD_ADDR = 0x27;
constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;
constexpr uint8_t I2C_SDA_PIN = D3;
constexpr uint8_t I2C_SCL_PIN = D4;

constexpr uint8_t MCP1_ADDR = 0x20;
constexpr uint8_t MCP2_ADDR = 0x21;
constexpr uint8_t MCP3_ADDR = 0x22;
constexpr uint8_t MCP4_ADDR = 0x23;

constexpr uint32_t INPUT_POLL_MS = 10;
constexpr uint32_t DEBOUNCE_MS = 35;
constexpr uint32_t LCD_REFRESH_MS = 250;
constexpr uint32_t SERIAL_LOG_MS = 1000;
constexpr uint32_t ARM_WINDOW_MS = 5000;
constexpr uint32_t ENCODER_DOUBLE_CLICK_MS = 350;
constexpr uint32_t ENCODER_STEP_COOLDOWN_MS = 90;

// Pokud se po fyzickem testu ukaze, ze otoceni doprava posouva menu nahoru,
// zmen na true. Cilem je: doprava = dolu, doleva = nahoru.
constexpr bool ENCODER_REVERSE_MENU_DIRECTION = false;

enum class Difficulty : uint8_t { Easy, Medium, Hard };
enum class MathMode : uint8_t { Off, Age8, Age10, Age12, Age14 };

struct GameSettings {
  Difficulty difficulty = Difficulty::Easy;
  MathMode mathMode = MathMode::Off;
  uint16_t gameMinutes = 30;
  bool soundEnabled = true;
  bool smokeEnabled = true;
  bool vibrationEnabled = true;
};

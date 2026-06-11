#pragma once

#include <Arduino.h>
#include "config.h"

enum class McpPort : uint8_t { A, B };

struct McpPin {
  uint8_t address;
  McpPort port;
  uint8_t bit;
};

enum InputId : uint8_t {
  IN_S1, IN_S2, IN_S3, IN_S4, IN_S5_LEFT, IN_S5_RIGHT, IN_ARM, IN_STABILIZE,
  IN_L1, IN_L2, IN_L3, IN_L4, IN_L5, IN_L6, IN_W1, IN_W2,
  IN_W3,
  IN_W4, IN_W5, IN_W6, IN_ENC_CLK, IN_ENC_DT, IN_ENC_SW,
  INPUT_COUNT
};

enum OutputId : uint8_t {
  OUT_S1_GREEN, OUT_S2_GREEN, OUT_S3_GREEN, OUT_S4_GREEN, OUT_S5_GREEN,
  OUT_NODE1_RED, OUT_NODE2_RED, OUT_NODE3_RED, OUT_NODE4_RED, OUT_NODE5_RED,
  OUT_WIRE1_GREEN, OUT_WIRE1_RED, OUT_WIRE2_GREEN, OUT_WIRE2_RED, OUT_WIRE3_GREEN, OUT_WIRE3_RED,
  OUT_START_GREEN, OUT_GOAL_GREEN, OUT_REACTOR_ORANGE, OUT_REACTOR_RED,
  OUT_WARNING_LED_STRIP,
  OUT_LAB1_GREEN, OUT_LAB1_RED, OUT_LAB2_GREEN, OUT_LAB2_RED,
  OUT_LAB3_GREEN, OUT_LAB3_RED, OUT_LAB4_GREEN, OUT_LAB4_RED,
  OUT_LAB5_GREEN, OUT_LAB5_RED, OUT_VIBRATION, OUT_SMOKE_FAN, OUT_SIREN, OUT_BEEPER,
  OUTPUT_COUNT
};

constexpr McpPin INPUT_PINS[INPUT_COUNT] = {
  {MCP1_ADDR, McpPort::A, 0}, {MCP1_ADDR, McpPort::A, 1}, {MCP1_ADDR, McpPort::A, 2}, {MCP1_ADDR, McpPort::A, 3},
  {MCP1_ADDR, McpPort::A, 4}, {MCP1_ADDR, McpPort::A, 5}, {MCP1_ADDR, McpPort::A, 6}, {MCP1_ADDR, McpPort::A, 7},
  {MCP1_ADDR, McpPort::B, 0}, {MCP1_ADDR, McpPort::B, 1}, {MCP1_ADDR, McpPort::B, 2}, {MCP1_ADDR, McpPort::B, 3},
  {MCP1_ADDR, McpPort::B, 4}, {MCP1_ADDR, McpPort::B, 5}, {MCP1_ADDR, McpPort::B, 6}, {MCP1_ADDR, McpPort::B, 7},
  {MCP2_ADDR, McpPort::A, 0}, {MCP2_ADDR, McpPort::A, 1}, {MCP2_ADDR, McpPort::A, 2}, {MCP2_ADDR, McpPort::A, 3},
  {MCP2_ADDR, McpPort::B, 3}, {MCP2_ADDR, McpPort::B, 4}, {MCP2_ADDR, McpPort::B, 5}
};

constexpr McpPin OUTPUT_PINS[OUTPUT_COUNT] = {
  {MCP3_ADDR, McpPort::A, 0}, {MCP3_ADDR, McpPort::A, 1}, {MCP3_ADDR, McpPort::A, 2}, {MCP3_ADDR, McpPort::A, 3},
  {MCP3_ADDR, McpPort::A, 4}, {MCP3_ADDR, McpPort::A, 5}, {MCP3_ADDR, McpPort::A, 6}, {MCP3_ADDR, McpPort::A, 7},
  {MCP3_ADDR, McpPort::B, 0}, {MCP3_ADDR, McpPort::B, 1}, {MCP3_ADDR, McpPort::B, 2}, {MCP3_ADDR, McpPort::B, 3},
  {MCP3_ADDR, McpPort::B, 4}, {MCP3_ADDR, McpPort::B, 5}, {MCP3_ADDR, McpPort::B, 6}, {MCP3_ADDR, McpPort::B, 7},
  {MCP4_ADDR, McpPort::A, 2}, {MCP4_ADDR, McpPort::A, 2}, {MCP4_ADDR, McpPort::A, 0}, {MCP4_ADDR, McpPort::A, 1},
  {MCP4_ADDR, McpPort::A, 3},
  {MCP4_ADDR, McpPort::B, 0}, {MCP4_ADDR, McpPort::B, 1}, {MCP4_ADDR, McpPort::B, 2}, {MCP4_ADDR, McpPort::B, 3},
  {MCP4_ADDR, McpPort::B, 4}, {MCP4_ADDR, McpPort::B, 5}, {MCP4_ADDR, McpPort::B, 6}, {MCP4_ADDR, McpPort::B, 7},
  {MCP2_ADDR, McpPort::B, 6}, {MCP2_ADDR, McpPort::B, 7}, {MCP4_ADDR, McpPort::A, 7}, {MCP4_ADDR, McpPort::A, 6},
  {MCP4_ADDR, McpPort::A, 5}, {MCP4_ADDR, McpPort::A, 4}
};

constexpr McpPin KEYPAD_ROWS[4] = {
  {MCP2_ADDR, McpPort::A, 4}, {MCP2_ADDR, McpPort::A, 5}, {MCP2_ADDR, McpPort::A, 6}, {MCP2_ADDR, McpPort::A, 7}
};

constexpr McpPin KEYPAD_COLS[3] = {
  {MCP2_ADDR, McpPort::B, 0}, {MCP2_ADDR, McpPort::B, 1}, {MCP2_ADDR, McpPort::B, 2}
};

constexpr const char* INPUT_NAMES[INPUT_COUNT] = {
  "S1", "S2", "S3", "S4", "S5L", "S5R", "ARM", "STAB", "L1", "L2", "L3", "L4", "L5", "L6",
  "W1", "W2", "W3", "W4", "W5", "W6", "ECLK", "EDT", "ESW"
};

#pragma once

#include <Arduino.h>
#include <Wire.h>
#include "HardwareMap.h"

struct DebouncedState {
  bool stable = HIGH;
  bool raw = HIGH;
  bool fell = false;
  bool rose = false;
  uint32_t changedAt = 0;
};

class IOExpanderManager {
public:
  void begin();
  bool devicePresent(uint8_t address);
  bool allExpectedPresent();
  void poll();
  bool input(InputId id) const { return _inputs[id].stable; }
  bool fell(InputId id) const { return _inputs[id].fell; }
  bool rose(InputId id) const { return _inputs[id].rose; }
  bool active(InputId id) const { return _inputs[id].stable == LOW; }
  void set(OutputId id, bool on);
  void allOff();
  bool digitalRead(McpPin pin);
  void digitalWrite(McpPin pin, bool high);
  void setPinMode(McpPin pin, bool input, bool pullup);
  uint8_t scanI2c(uint8_t* addresses, uint8_t maxCount);

private:
  uint8_t slot(uint8_t address) const { return address - MCP1_ADDR; }
  uint8_t regGpio(McpPort port) const { return port == McpPort::A ? 0x12 : 0x13; }
  uint8_t regOlat(McpPort port) const { return port == McpPort::A ? 0x14 : 0x15; }
  uint8_t readReg(uint8_t address, uint8_t reg);
  void writeReg(uint8_t address, uint8_t reg, uint8_t value);
  void commit(uint8_t address);

  uint8_t _iodirA[4] = {0xFF, 0xFF, 0xFF, 0xFF};
  uint8_t _iodirB[4] = {0xFF, 0xFF, 0xFF, 0xFF};
  uint8_t _gppuA[4] = {0xFF, 0xFF, 0xFF, 0xFF};
  uint8_t _gppuB[4] = {0xFF, 0xFF, 0xFF, 0xFF};
  uint8_t _outA[4] = {0, 0, 0, 0};
  uint8_t _outB[4] = {0, 0, 0, 0};
  DebouncedState _inputs[INPUT_COUNT];
};

#pragma once

#include <Arduino.h>
#include <Wire.h>
#include "config.h"

class LcdUi {
public:
  void begin();
  void show(const char* line1, const char* line2);
  void line(uint8_t row, const char* text);
  void menu(const char* title, const char* item);
  void timeScreen(uint32_t remainingSec, const char* status);
  void codeEntry(const char* entered, uint8_t len, uint8_t total, bool mask);

private:
  void command(uint8_t value);
  void writeChar(char value);
  void setCursor(uint8_t col, uint8_t row);
  void clear();
  void invalidateCache();
  void send(uint8_t value, uint8_t mode);
  void write4bits(uint8_t value);
  void expanderWrite(uint8_t value);
  void pulseEnable(uint8_t value);

  uint8_t _backlight = 0x08;
  char _cache[LCD_ROWS][LCD_COLS + 1] = {{0}};
};

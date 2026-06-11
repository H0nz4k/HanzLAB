#include "LcdUi.h"

namespace {
constexpr uint8_t LCD_CLEARDISPLAY = 0x01;
constexpr uint8_t LCD_RETURNHOME = 0x02;
constexpr uint8_t LCD_ENTRYMODESET = 0x04;
constexpr uint8_t LCD_DISPLAYCONTROL = 0x08;
constexpr uint8_t LCD_FUNCTIONSET = 0x20;
constexpr uint8_t LCD_SETDDRAMADDR = 0x80;

constexpr uint8_t LCD_ENTRYLEFT = 0x02;
constexpr uint8_t LCD_DISPLAYON = 0x04;
constexpr uint8_t LCD_2LINE = 0x08;
constexpr uint8_t LCD_5x8DOTS = 0x00;
constexpr uint8_t LCD_4BITMODE = 0x00;

constexpr uint8_t PIN_ENABLE = 0x04;
constexpr uint8_t PIN_READ_WRITE = 0x02;
constexpr uint8_t PIN_REGISTER_SELECT = 0x01;
}

void LcdUi::begin() {
  delay(50);
  expanderWrite(_backlight);
  delay(100);

  write4bits(0x03 << 4);
  delayMicroseconds(4500);
  write4bits(0x03 << 4);
  delayMicroseconds(4500);
  write4bits(0x03 << 4);
  delayMicroseconds(150);
  write4bits(0x02 << 4);

  command(LCD_FUNCTIONSET | LCD_4BITMODE | LCD_2LINE | LCD_5x8DOTS);
  command(LCD_DISPLAYCONTROL | LCD_DISPLAYON);
  clear();
  invalidateCache();
  command(LCD_ENTRYMODESET | LCD_ENTRYLEFT);
  show(FW_NAME, FW_VERSION);
}

void LcdUi::show(const char* line1, const char* line2) {
  line(0, line1);
  line(1, line2);
}

void LcdUi::line(uint8_t row, const char* text) {
  if (row >= LCD_ROWS) return;

  char next[LCD_COLS + 1];
  for (uint8_t i = 0; i < LCD_COLS; i++) {
    next[i] = text[i] ? text[i] : ' ';
    if (!text[i]) {
      for (uint8_t j = i + 1; j < LCD_COLS; j++) next[j] = ' ';
      break;
    }
  }
  next[LCD_COLS] = '\0';

  if (strncmp(_cache[row], next, LCD_COLS) == 0) return;

  setCursor(0, row);
  for (uint8_t i = 0; i < LCD_COLS; i++) writeChar(next[i]);
  memcpy(_cache[row], next, LCD_COLS + 1);
}

void LcdUi::menu(const char* title, const char* item) {
  char bottom[LCD_COLS + 1];
  bottom[0] = '>';
  uint8_t i = 0;
  for (; item[i] && i < LCD_COLS - 1; i++) bottom[i + 1] = item[i];
  for (uint8_t j = i + 1; j < LCD_COLS; j++) bottom[j] = ' ';
  bottom[LCD_COLS] = '\0';

  line(0, title);
  line(1, bottom);
}

void LcdUi::timeScreen(uint32_t remainingSec, const char* status) {
  char top[17];
  snprintf(top, sizeof(top), "CAS %02lu:%02lu", remainingSec / 60, remainingSec % 60);
  show(top, status);
}

void LcdUi::codeEntry(const char* entered, uint8_t len, uint8_t total, bool mask) {
  char bottom[LCD_COLS + 1];
  uint8_t pos = 0;
  for (; pos < len && pos < LCD_COLS; pos++) bottom[pos] = mask ? '*' : entered[pos];
  for (; pos < total && pos < LCD_COLS; pos++) bottom[pos] = '_';
  for (; pos < LCD_COLS; pos++) bottom[pos] = ' ';
  bottom[LCD_COLS] = '\0';

  line(0, "ZADEJ KOD #");
  line(1, bottom);
}

void LcdUi::command(uint8_t value) {
  send(value, 0);
}

void LcdUi::writeChar(char value) {
  send((uint8_t)value, PIN_REGISTER_SELECT);
}

void LcdUi::setCursor(uint8_t col, uint8_t row) {
  static const uint8_t rowOffsets[] = {0x00, 0x40};
  if (row >= LCD_ROWS) row = LCD_ROWS - 1;
  command(LCD_SETDDRAMADDR | (col + rowOffsets[row]));
}

void LcdUi::clear() {
  command(LCD_CLEARDISPLAY);
  delayMicroseconds(2000);
  invalidateCache();
}

void LcdUi::invalidateCache() {
  for (uint8_t row = 0; row < LCD_ROWS; row++) {
    for (uint8_t col = 0; col < LCD_COLS; col++) _cache[row][col] = '\0';
    _cache[row][LCD_COLS] = '\0';
  }
}

void LcdUi::send(uint8_t value, uint8_t mode) {
  const uint8_t high = value & 0xF0;
  const uint8_t low = (value << 4) & 0xF0;
  write4bits(high | mode);
  write4bits(low | mode);
}

void LcdUi::write4bits(uint8_t value) {
  expanderWrite(value);
  pulseEnable(value);
}

void LcdUi::expanderWrite(uint8_t value) {
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(value | _backlight);
  Wire.endTransmission();
}

void LcdUi::pulseEnable(uint8_t value) {
  expanderWrite(value | PIN_ENABLE);
  delayMicroseconds(1);
  expanderWrite(value & ~PIN_ENABLE & ~PIN_READ_WRITE);
  delayMicroseconds(50);
}

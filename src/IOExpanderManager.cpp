#include "IOExpanderManager.h"

void IOExpanderManager::begin() {
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(100000);

  for (uint8_t i = 0; i < 4; i++) {
    _iodirA[i] = 0xFF;
    _iodirB[i] = 0xFF;
    _gppuA[i] = 0xFF;
    _gppuB[i] = 0xFF;
    _outA[i] = 0;
    _outB[i] = 0;
  }

  for (uint8_t i = 0; i < OUTPUT_COUNT; i++) setPinMode(OUTPUT_PINS[i], false, false);
  for (uint8_t i = 0; i < 4; i++) setPinMode(KEYPAD_ROWS[i], false, false);
  for (uint8_t i = 0; i < 4; i++) commit(MCP1_ADDR + i);
  allOff();
  for (uint8_t i = 0; i < 4; i++) digitalWrite(KEYPAD_ROWS[i], HIGH);
  poll();
}

bool IOExpanderManager::devicePresent(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

bool IOExpanderManager::allExpectedPresent() {
  return devicePresent(LCD_ADDR) && devicePresent(MCP1_ADDR) && devicePresent(MCP2_ADDR) &&
         devicePresent(MCP3_ADDR) && devicePresent(MCP4_ADDR);
}

void IOExpanderManager::poll() {
  const uint32_t nowMs = millis();
  for (uint8_t i = 0; i < INPUT_COUNT; i++) {
    const bool now = digitalRead(INPUT_PINS[i]);
    _inputs[i].fell = false;
    _inputs[i].rose = false;
    if (now != _inputs[i].raw) {
      _inputs[i].raw = now;
      _inputs[i].changedAt = nowMs;
    }
    if (now != _inputs[i].stable && nowMs - _inputs[i].changedAt >= DEBOUNCE_MS) {
      const bool old = _inputs[i].stable;
      _inputs[i].stable = now;
      _inputs[i].fell = old == HIGH && now == LOW;
      _inputs[i].rose = old == LOW && now == HIGH;
    }
  }
}

void IOExpanderManager::set(OutputId id, bool on) {
  if (id >= OUTPUT_COUNT) return;
  digitalWrite(OUTPUT_PINS[id], on);
}

void IOExpanderManager::allOff() {
  for (uint8_t i = 0; i < 4; i++) {
    _outA[i] = 0;
    _outB[i] = 0;
    writeReg(MCP1_ADDR + i, 0x14, 0);
    writeReg(MCP1_ADDR + i, 0x15, 0);
  }
}

bool IOExpanderManager::digitalRead(McpPin pin) {
  return bitRead(readReg(pin.address, regGpio(pin.port)), pin.bit);
}

void IOExpanderManager::digitalWrite(McpPin pin, bool high) {
  uint8_t& out = pin.port == McpPort::A ? _outA[slot(pin.address)] : _outB[slot(pin.address)];
  if (high) bitSet(out, pin.bit); else bitClear(out, pin.bit);
  writeReg(pin.address, regOlat(pin.port), out);
}

void IOExpanderManager::setPinMode(McpPin pin, bool input, bool pullup) {
  uint8_t& iodir = pin.port == McpPort::A ? _iodirA[slot(pin.address)] : _iodirB[slot(pin.address)];
  uint8_t& gppu = pin.port == McpPort::A ? _gppuA[slot(pin.address)] : _gppuB[slot(pin.address)];
  if (input) bitSet(iodir, pin.bit); else bitClear(iodir, pin.bit);
  if (pullup) bitSet(gppu, pin.bit); else bitClear(gppu, pin.bit);
}

uint8_t IOExpanderManager::scanI2c(uint8_t* addresses, uint8_t maxCount) {
  uint8_t count = 0;
  for (uint8_t a = 1; a < 127; a++) {
    if (devicePresent(a)) {
      if (count < maxCount) addresses[count] = a;
      count++;
    }
  }
  return count;
}

uint8_t IOExpanderManager::readReg(uint8_t address, uint8_t reg) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return 0xFF;
  Wire.requestFrom(address, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0xFF;
}

void IOExpanderManager::writeReg(uint8_t address, uint8_t reg, uint8_t value) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

void IOExpanderManager::commit(uint8_t address) {
  const uint8_t s = slot(address);
  writeReg(address, 0x00, _iodirA[s]);
  writeReg(address, 0x01, _iodirB[s]);
  writeReg(address, 0x0C, _gppuA[s]);
  writeReg(address, 0x0D, _gppuB[s]);
  writeReg(address, 0x14, _outA[s]);
  writeReg(address, 0x15, _outB[s]);
}

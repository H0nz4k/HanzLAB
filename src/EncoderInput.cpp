#include "EncoderInput.h"

void EncoderInput::begin(IOExpanderManager& io) {
  _lastClk = io.digitalRead(INPUT_PINS[IN_ENC_CLK]);
}

void EncoderInput::update(IOExpanderManager& io) {
  const uint32_t now = millis();
  if (_pendingClick && now - _pendingClickAt > ENCODER_DOUBLE_CLICK_MS) {
    _pendingClick = false;
    _singleClick = true;
  }

  if (io.fell(IN_ENC_SW)) {
    if (_pendingClick && now - _pendingClickAt <= ENCODER_DOUBLE_CLICK_MS) {
      _pendingClick = false;
      _doubleClick = true;
    } else {
      _pendingClick = true;
      _pendingClickAt = now;
    }
  }

  const bool clk = io.digitalRead(INPUT_PINS[IN_ENC_CLK]);
  if (clk == _lastClk) return;
  _lastClk = clk;

  // Detekujeme jen sestupnou hranu CLK. Je to mnohem odolnejsi pro MCP23017 pres I2C
  // nez pocitani vsech kvadraturnich prechodu.
  if (clk == HIGH) return;
  if (_queuedStep != 0 || now - _lastStepAt < ENCODER_STEP_COOLDOWN_MS) return;

  const bool dt = io.digitalRead(INPUT_PINS[IN_ENC_DT]);
  int8_t step = dt ? 1 : -1;
  if (ENCODER_REVERSE_MENU_DIRECTION) step = -step;
  _queuedStep = step;
  _lastStepAt = now;
  }

int8_t EncoderInput::takeSteps() {
  const int8_t step = _queuedStep;
  _queuedStep = 0;
  return step;
}

bool EncoderInput::takeClick() {
  const bool c = _singleClick;
  _singleClick = false;
  return c;
}

bool EncoderInput::takeBack() {
  const bool b = _doubleClick;
  _doubleClick = false;
  return b;
}

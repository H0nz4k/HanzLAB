#pragma once

#include <Arduino.h>
#include "config.h"
#include "IOExpanderManager.h"

class EncoderInput {
public:
  void begin(IOExpanderManager& io);
  void update(IOExpanderManager& io);
  int8_t takeSteps();
  bool takeClick();
  bool takeBack();

private:
  bool _lastClk = HIGH;
  int8_t _queuedStep = 0;
  uint32_t _lastStepAt = 0;
  bool _pendingClick = false;
  bool _singleClick = false;
  bool _doubleClick = false;
  uint32_t _pendingClickAt = 0;
};

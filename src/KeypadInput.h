#pragma once

#include <Arduino.h>
#include "IOExpanderManager.h"

class KeypadInput {
public:
  char update(IOExpanderManager& io);

private:
  char _last = 0;
  uint32_t _lastAt = 0;
};

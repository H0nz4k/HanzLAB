#include "KeypadInput.h"

char KeypadInput::update(IOExpanderManager& io) {
  static constexpr char KEYS[4][3] = {
    {'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}, {'*', '0', '#'}
  };
  char found = 0;
  for (uint8_t r = 0; r < 4; r++) {
    for (uint8_t rr = 0; rr < 4; rr++) io.digitalWrite(KEYPAD_ROWS[rr], rr == r ? LOW : HIGH);
    delayMicroseconds(120);
    for (uint8_t c = 0; c < 3; c++) {
      if (io.digitalRead(KEYPAD_COLS[c]) == LOW) found = KEYS[r][c];
    }
  }
  for (uint8_t r = 0; r < 4; r++) io.digitalWrite(KEYPAD_ROWS[r], HIGH);

  if (!found) {
    _last = 0;
    return 0;
  }
  if (found != _last || millis() - _lastAt > 500) {
    _last = found;
    _lastAt = millis();
    return found;
  }
  return 0;
}

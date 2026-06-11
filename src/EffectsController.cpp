#include "EffectsController.h"

namespace {
const BeepStep BEEP_CLICK[] = {
  {30, true}, {0, false}
};

const BeepStep BEEP_OK[] = {
  {45, true}, {50, false}, {70, true}, {0, false}
};

const BeepStep BEEP_ALMOST[] = {
  {80, true}, {80, false}, {80, true}, {80, false}, {160, true}, {0, false}
};

const BeepStep BEEP_ERROR[] = {
  {180, true}, {80, false}, {80, true}, {0, false}
};

const BeepStep BEEP_PUZZLE_DONE[] = {
  {60, true}, {60, false}, {60, true}, {60, false}, {180, true}, {0, false}
};

const BeepStep BEEP_WIN[] = {
  {80, true}, {80, false}, {80, true}, {80, false}, {160, true}, {100, false}, {240, true}, {0, false}
};

const BeepStep BEEP_FAIL[] = {
  {250, true}, {150, false}, {250, true}, {150, false}, {250, true}, {0, false}
};

const BeepStep BEEP_BOOT_OK[] = {
  {120, true}, {0, false}
};

const BeepStep BEEP_BOOT_FAIL[] = {
  {500, true}, {0, false}
};
}

void EffectsController::begin(IOExpanderManager& io) {
  io.set(OUT_VIBRATION, false);
  io.set(OUT_SMOKE_FAN, false);
  io.set(OUT_SIREN, false);
  io.set(OUT_BEEPER, false);
  io.set(OUT_REACTOR_RED, false);
  io.set(OUT_REACTOR_ORANGE, false);
  io.set(OUT_WARNING_LED_STRIP, false);
}

void EffectsController::setMode(EffectMode mode) {
  _mode = mode;
}

void EffectsController::tick(IOExpanderManager& io, const GameSettings& settings, uint32_t remainingSec) {
  const uint32_t now = millis();
  const uint32_t blinkRate = remainingSec < 60 ? 180 : (remainingSec < 180 ? 350 : 700);
  if (now - _lastBlink >= blinkRate) {
    _lastBlink = now;
    _blink = !_blink;
  }

  io.set(OUT_BEEPER, settings.soundEnabled && tickBeeperPattern(now));

  if (_mode == EffectMode::Fail) {
    io.set(OUT_REACTOR_RED, _blink);
    io.set(OUT_REACTOR_ORANGE, false);
    io.set(OUT_SIREN, true);
    io.set(OUT_SMOKE_FAN, settings.smokeEnabled);
    io.set(OUT_VIBRATION, settings.vibrationEnabled && _blink);
    io.set(OUT_WARNING_LED_STRIP, _blink);
    return;
  }

  io.set(OUT_SIREN, false);
  io.set(OUT_SMOKE_FAN, false);
  io.set(OUT_VIBRATION, _mode == EffectMode::Game && settings.vibrationEnabled && remainingSec < 60 && _blink);
  io.set(OUT_REACTOR_RED, _mode == EffectMode::Game && remainingSec < 60 && _blink);
  io.set(OUT_REACTOR_ORANGE, _mode == EffectMode::Game ? _blink : _mode == EffectMode::Win);
  io.set(OUT_WARNING_LED_STRIP, _mode == EffectMode::Game && remainingSec < 60 && _blink);
}

void EffectsController::pulseBeep(uint16_t ms) {
  static BeepStep pulse[2];
  pulse[0] = {ms, true};
  pulse[1] = {0, false};
  _beepPattern = pulse;
  _beepStep = 0;
  _beepStepStarted = millis();
}

void EffectsController::play(BeepPattern pattern) {
  switch (pattern) {
    case BeepPattern::Click: _beepPattern = BEEP_CLICK; break;
    case BeepPattern::Ok: _beepPattern = BEEP_OK; break;
    case BeepPattern::Almost: _beepPattern = BEEP_ALMOST; break;
    case BeepPattern::Error: _beepPattern = BEEP_ERROR; break;
    case BeepPattern::PuzzleDone: _beepPattern = BEEP_PUZZLE_DONE; break;
    case BeepPattern::Win: _beepPattern = BEEP_WIN; break;
    case BeepPattern::Fail: _beepPattern = BEEP_FAIL; break;
    case BeepPattern::BootOk: _beepPattern = BEEP_BOOT_OK; break;
    case BeepPattern::BootFail: _beepPattern = BEEP_BOOT_FAIL; break;
  }
  _beepStep = 0;
  _beepStepStarted = millis();
}

bool EffectsController::tickBeeperPattern(uint32_t now) {
  if (!_beepPattern) return false;

  const BeepStep* step = &_beepPattern[_beepStep];
  if (step->durationMs == 0) {
    _beepPattern = nullptr;
    return false;
  }

  if (now - _beepStepStarted >= step->durationMs) {
    _beepStep++;
    _beepStepStarted = now;
    step = &_beepPattern[_beepStep];
    if (step->durationMs == 0) {
      _beepPattern = nullptr;
      return false;
    }
  }

  return step->on;
}

#pragma once

#include <Arduino.h>
#include "IOExpanderManager.h"
#include "config.h"

enum class EffectMode : uint8_t { Idle, Game, Win, Fail };
enum class BeepPattern : uint8_t { Click, Ok, Almost, Error, PuzzleDone, Win, Fail, BootOk, BootFail };

struct BeepStep {
  uint16_t durationMs;
  bool on;
};

class EffectsController {
public:
  void begin(IOExpanderManager& io);
  void setMode(EffectMode mode);
  void tick(IOExpanderManager& io, const GameSettings& settings, uint32_t remainingSec);
  void pulseBeep(uint16_t ms);
  void play(BeepPattern pattern);

private:
  EffectMode _mode = EffectMode::Idle;
  uint32_t _lastBlink = 0;
  uint32_t _beepStepStarted = 0;
  const BeepStep* _beepPattern = nullptr;
  uint8_t _beepStep = 0;
  bool _blink = false;

  bool tickBeeperPattern(uint32_t now);
};

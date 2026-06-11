#pragma once

#include <Arduino.h>
#include "IOExpanderManager.h"
#include "config.h"

enum class S5Position : uint8_t { Left, Center, Right, Invalid };

class PuzzleSwitches {
public:
  void begin(Difficulty difficulty);
  bool update(IOExpanderManager& io);
  uint8_t correctCount(IOExpanderManager& io) const;
  void render(IOExpanderManager& io) const;

private:
  bool _target[4] = {LOW, HIGH, LOW, HIGH};
  S5Position _s5Target = S5Position::Center;
  S5Position s5(IOExpanderManager& io) const;
};

class PuzzleWires {
public:
  void begin(Difficulty difficulty);
  bool update(IOExpanderManager& io);
  uint8_t correctCount(IOExpanderManager& io) const;
  void render(IOExpanderManager& io) const;

private:
  bool _target[6] = {LOW, HIGH, LOW, HIGH, LOW, HIGH};
  uint8_t _activeCount = 3;
};

class PuzzleMaze {
public:
  void begin(Difficulty difficulty);
  bool update(IOExpanderManager& io);
  uint8_t correctCount(IOExpanderManager& io) const;
  void render(IOExpanderManager& io) const;

private:
  bool _target[6] = {LOW, HIGH, LOW, HIGH, LOW, HIGH};
};

#include "Puzzles.h"

void PuzzleSwitches::begin(Difficulty difficulty) {
  if (difficulty == Difficulty::Easy) {
    bool t[4] = {LOW, HIGH, LOW, HIGH};
    memcpy(_target, t, sizeof(_target));
    _s5Target = S5Position::Center;
  } else if (difficulty == Difficulty::Medium) {
    bool t[4] = {HIGH, LOW, LOW, HIGH};
    memcpy(_target, t, sizeof(_target));
    _s5Target = S5Position::Left;
  } else {
    bool t[4] = {LOW, LOW, HIGH, HIGH};
    memcpy(_target, t, sizeof(_target));
    _s5Target = S5Position::Right;
  }
}

bool PuzzleSwitches::update(IOExpanderManager& io) {
  render(io);
  return correctCount(io) == 5;
}

uint8_t PuzzleSwitches::correctCount(IOExpanderManager& io) const {
  uint8_t c = 0;
  for (uint8_t i = 0; i < 4; i++) if (io.input((InputId)(IN_S1 + i)) == _target[i]) c++;
  if (s5(io) == _s5Target) c++;
  return c;
}

void PuzzleSwitches::render(IOExpanderManager& io) const {
  io.set(OUT_S1_GREEN, io.input(IN_S1) == _target[0]);
  io.set(OUT_S2_GREEN, io.input(IN_S2) == _target[1]);
  io.set(OUT_S3_GREEN, io.input(IN_S3) == _target[2]);
  io.set(OUT_S4_GREEN, io.input(IN_S4) == _target[3]);
  io.set(OUT_S5_GREEN, s5(io) == _s5Target);
  const uint8_t ok = correctCount(io);
  io.set(OUT_NODE1_RED, ok < 1);
  io.set(OUT_NODE2_RED, ok < 2);
  io.set(OUT_NODE3_RED, ok < 3);
  io.set(OUT_NODE4_RED, ok < 4);
  io.set(OUT_NODE5_RED, ok < 5);
}

S5Position PuzzleSwitches::s5(IOExpanderManager& io) const {
  const bool left = io.input(IN_S5_LEFT);
  const bool right = io.input(IN_S5_RIGHT);
  if (left == LOW && right == HIGH) return S5Position::Left;
  if (left == HIGH && right == HIGH) return S5Position::Center;
  if (left == HIGH && right == LOW) return S5Position::Right;
  return S5Position::Invalid;
}

void PuzzleWires::begin(Difficulty difficulty) {
  _activeCount = difficulty == Difficulty::Easy ? 3 : (difficulty == Difficulty::Medium ? 4 : 6);
  bool t[6] = {LOW, HIGH, LOW, HIGH, LOW, HIGH};
  memcpy(_target, t, sizeof(_target));
}

bool PuzzleWires::update(IOExpanderManager& io) {
  render(io);
  return correctCount(io) >= _activeCount;
}

uint8_t PuzzleWires::correctCount(IOExpanderManager& io) const {
  uint8_t c = 0;
  for (uint8_t i = 0; i < _activeCount; i++) if (io.input((InputId)(IN_W1 + i)) == _target[i]) c++;
  return c;
}

void PuzzleWires::render(IOExpanderManager& io) const {
  const uint8_t c = correctCount(io);
  io.set(OUT_WIRE1_GREEN, c >= 1);
  io.set(OUT_WIRE1_RED, c < 1);
  io.set(OUT_WIRE2_GREEN, c >= 2);
  io.set(OUT_WIRE2_RED, c < 2);
  io.set(OUT_WIRE3_GREEN, c >= _activeCount);
  io.set(OUT_WIRE3_RED, c < _activeCount);
}

void PuzzleMaze::begin(Difficulty) {
  bool t[6] = {LOW, HIGH, LOW, HIGH, LOW, HIGH};
  memcpy(_target, t, sizeof(_target));
}

bool PuzzleMaze::update(IOExpanderManager& io) {
  render(io);
  return correctCount(io) == 6;
}

uint8_t PuzzleMaze::correctCount(IOExpanderManager& io) const {
  uint8_t c = 0;
  for (uint8_t i = 0; i < 6; i++) if (io.input((InputId)(IN_L1 + i)) == _target[i]) c++;
  return c;
}

void PuzzleMaze::render(IOExpanderManager& io) const {
  const uint8_t okCount = correctCount(io);
  // REV-FINAL-1 has START GREEN and GOAL GREEN on one shared MCP output.
  io.set(OUT_START_GREEN, true);
  for (uint8_t i = 0; i < 4; i++) {
    const bool ok = io.input((InputId)(IN_L1 + i)) == _target[i];
    io.set((OutputId)(OUT_LAB1_GREEN + i * 2), ok);
    io.set((OutputId)(OUT_LAB1_RED + i * 2), !ok);
  }
  io.set(OUT_LAB5_GREEN, io.input(IN_L5) == _target[4]);
  io.set(OUT_LAB5_RED, io.input(IN_L5) != _target[4]);
  io.set(OUT_WARNING_LED_STRIP, io.input(IN_L6) != _target[5] && okCount < 6);
}

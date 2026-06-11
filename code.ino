#include <Arduino.h>
#include "src/config.h"
#include "src/IOExpanderManager.h"
#include "src/LcdUi.h"
#include "src/EncoderInput.h"
#include "src/KeypadInput.h"
#include "src/EffectsController.h"
#include "src/Puzzles.h"

enum class AppScreen : uint8_t {
  Boot,
  I2cTest,
  MainMenu,
  DifficultyMenu,
  SettingsMenu,
  MathMenu,
  ServiceMenu,
  ServiceInputs,
  ServiceMazeTest,
  ServiceKeypadTest,
  ServiceI2c,
  ServiceLedTest,
  ServiceLedManualTest,
  ServiceEffectTest,
  ServicePowerManualTest,
  Game,
  CodeEntry,
  Win,
  Fail,
  Info
};

enum class GamePhase : uint8_t {
  Switches,
  Maze,
  Wires,
  FinalSequence,
  FinalCode
};

IOExpanderManager io;
LcdUi lcd;
EncoderInput encoder;
KeypadInput keypad;
EffectsController effects;
PuzzleSwitches switchesPuzzle;
PuzzleMaze mazePuzzle;
PuzzleWires wiresPuzzle;
GameSettings settings;

AppScreen screen = AppScreen::Boot;
GamePhase phase = GamePhase::Switches;
uint8_t mainMenuIndex = 0;
uint8_t difficultyIndex = 0;
uint8_t settingsIndex = 0;
uint8_t serviceIndex = 0;
uint8_t mathIndex = 0;
uint8_t inputTestIndex = 0;
uint32_t gameStartedAt = 0;
uint32_t lastLcdAt = 0;
uint32_t lastSerialAt = 0;
uint32_t armStartedAt = 0;
uint32_t gameFeedbackUntil = 0;
char gameFeedback[17] = "";
uint8_t lastSwitchCorrect = 255;
uint8_t lastMazeCorrect = 255;
uint8_t lastWireCorrect = 255;
char finalCode[7] = "315712";
char enteredCode[7] = "";
uint8_t enteredLen = 0;
bool i2cOk = false;

const char* MAIN_MENU[] = {"START HRY", "NASTAVENI", "SERVIS", "INFO"};
constexpr uint8_t MAIN_MENU_COUNT = sizeof(MAIN_MENU) / sizeof(MAIN_MENU[0]);
const char* DIFF_MENU[] = {"EASY", "MEDIUM", "HARD"};
constexpr uint8_t DIFF_MENU_COUNT = sizeof(DIFF_MENU) / sizeof(DIFF_MENU[0]);
const char* SETTINGS_MENU[] = {"CAS HRY", "MATEMATIKA", "ZVUK", "KOUR", "VIBRACE", "ZPET"};
constexpr uint8_t SETTINGS_MENU_COUNT = sizeof(SETTINGS_MENU) / sizeof(SETTINGS_MENU[0]);
const char* MATH_MENU[] = {"VYPNUTO", "8 LET", "10 LET", "12 LET", "14 LET"};
constexpr uint8_t MATH_MENU_COUNT = sizeof(MATH_MENU) / sizeof(MATH_MENU[0]);
const char* SERVICE_MENU[] = {"TEST VSTUPU", "TEST BLUDISTE", "TEST KLAVES", "I2C SCAN", "TEST LED", "LED MANUAL", "TEST EFEKTU", "POWER MANUAL", "ZPET"};
constexpr uint8_t SERVICE_MENU_COUNT = sizeof(SERVICE_MENU) / sizeof(SERVICE_MENU[0]);

const char KEYPAD_TEST_SEQUENCE[] = {'1', '2', '3', '4', '5', '6', '7', '8', '9', '*', '0', '#'};
constexpr uint8_t KEYPAD_TEST_COUNT = sizeof(KEYPAD_TEST_SEQUENCE) / sizeof(KEYPAD_TEST_SEQUENCE[0]);
uint8_t keypadTestIndex = 0;
uint32_t keypadTestMessageUntil = 0;
char keypadTestLast = 0;
bool keypadTestLastOk = true;
bool keypadTestComplete = false;

struct LedTestStep {
  OutputId output;
  const char* label;
};

const LedTestStep LED_TEST_STEPS[] = {
  {OUT_S1_GREEN, "S1 GREEN"},
  {OUT_S2_GREEN, "S2 GREEN"},
  {OUT_S3_GREEN, "S3 GREEN"},
  {OUT_S4_GREEN, "S4 GREEN"},
  {OUT_S5_GREEN, "S5 GREEN"},
  {OUT_NODE1_RED, "NODE1 RED"},
  {OUT_NODE2_RED, "NODE2 RED"},
  {OUT_NODE3_RED, "NODE3 RED"},
  {OUT_NODE4_RED, "NODE4 RED"},
  {OUT_NODE5_RED, "NODE5 RED"},
  {OUT_WIRE1_GREEN, "WIRE1 GREEN"},
  {OUT_WIRE1_RED, "WIRE1 RED"},
  {OUT_WIRE2_GREEN, "WIRE2 GREEN"},
  {OUT_WIRE2_RED, "WIRE2 RED"},
  {OUT_WIRE3_GREEN, "WIRE3 GREEN"},
  {OUT_WIRE3_RED, "WIRE3 RED"},
  {OUT_START_GREEN, "START+GOAL"},
  {OUT_REACTOR_ORANGE, "REACTOR ORANGE"},
  {OUT_REACTOR_RED, "REACTOR RED"},
  {OUT_WARNING_LED_STRIP, "WARNING STRIP"},
  {OUT_LAB1_GREEN, "LAB1 GREEN"},
  {OUT_LAB1_RED, "LAB1 RED"},
  {OUT_LAB2_GREEN, "LAB2 GREEN"},
  {OUT_LAB2_RED, "LAB2 RED"},
  {OUT_LAB3_GREEN, "LAB3 GREEN"},
  {OUT_LAB3_RED, "LAB3 RED"},
  {OUT_LAB4_GREEN, "LAB4 GREEN"},
  {OUT_LAB4_RED, "LAB4 RED"},
  {OUT_LAB5_GREEN, "LAB5 GREEN"},
  {OUT_LAB5_RED, "LAB5 RED"}
};

constexpr uint8_t LED_TEST_STEP_COUNT = sizeof(LED_TEST_STEPS) / sizeof(LED_TEST_STEPS[0]);
uint8_t ledTestIndex = 0;
uint32_t ledTestLastAt = 0;
uint8_t ledManualIndex = 0;

struct PowerTestStep {
  OutputId output;
  const char* label;
};

const PowerTestStep POWER_TEST_STEPS[] = {
  {OUT_WARNING_LED_STRIP, "WARNING STRIP"},
  {OUT_BEEPER, "BEEPER"},
  {OUT_SIREN, "SIRENA"},
  {OUT_SMOKE_FAN, "KOUR + FAN"},
  {OUT_VIBRATION, "VIBRACE"}
};

constexpr uint8_t POWER_TEST_STEP_COUNT = sizeof(POWER_TEST_STEPS) / sizeof(POWER_TEST_STEPS[0]);
uint8_t powerManualIndex = 0;
bool powerManualOn[POWER_TEST_STEP_COUNT] = {false};

const LedTestStep MAZE_TEST_STEPS[] = {
  {OUT_START_GREEN, "START+GOAL"},
  {OUT_LAB1_GREEN, "LAB1 GREEN"},
  {OUT_LAB1_RED, "LAB1 RED"},
  {OUT_LAB2_GREEN, "LAB2 GREEN"},
  {OUT_LAB2_RED, "LAB2 RED"},
  {OUT_LAB3_GREEN, "LAB3 GREEN"},
  {OUT_LAB3_RED, "LAB3 RED"},
  {OUT_LAB4_GREEN, "LAB4 GREEN"},
  {OUT_LAB4_RED, "LAB4 RED"},
  {OUT_LAB5_GREEN, "LAB5 GREEN"},
  {OUT_LAB5_RED, "LAB5 RED"},
  {OUT_WARNING_LED_STRIP, "WARNING STRIP"}
};

constexpr uint8_t MAZE_TEST_STEP_COUNT = sizeof(MAZE_TEST_STEPS) / sizeof(MAZE_TEST_STEPS[0]);
uint8_t mazeTestIndex = 0;
uint32_t mazeTestLastAt = 0;
bool mazeTestShowLedName = false;

uint8_t wrapIndex(uint8_t index, int8_t step, uint8_t count) {
  if (count == 0 || step == 0) return index;
  if (step > 0) {
    return (index + 1 >= count) ? 0 : index + 1;
  }
  return (index == 0) ? count - 1 : index - 1;
}

void applyDifficultyDefaults() {
  if (settings.difficulty == Difficulty::Easy) {
    settings.gameMinutes = 30;
    if (settings.mathMode == MathMode::Off) settings.mathMode = MathMode::Age8;
  } else if (settings.difficulty == Difficulty::Medium) {
    settings.gameMinutes = 20;
    if (settings.mathMode == MathMode::Off || settings.mathMode == MathMode::Age8) settings.mathMode = MathMode::Age10;
  } else {
    settings.gameMinutes = 15;
    if ((uint8_t)settings.mathMode < (uint8_t)MathMode::Age12) settings.mathMode = MathMode::Age12;
  }
}

void generateFinalCode() {
  randomSeed(analogRead(A0) + millis());
  for (uint8_t i = 0; i < 6; i++) finalCode[i] = '0' + random(0, 10);
  finalCode[6] = '\0';
  enteredCode[0] = '\0';
  enteredLen = 0;
  Serial.print(F("DEBUG final code: "));
  Serial.println(finalCode);
}

void resetGameFeedbackCounters() {
  lastSwitchCorrect = 255;
  lastMazeCorrect = 255;
  lastWireCorrect = 255;
  gameFeedbackUntil = 0;
  gameFeedback[0] = '\0';
}

void setGameFeedback(const char* text, uint16_t durationMs = 1200) {
  strncpy(gameFeedback, text, sizeof(gameFeedback) - 1);
  gameFeedback[sizeof(gameFeedback) - 1] = '\0';
  gameFeedbackUntil = millis() + durationMs;
  lastLcdAt = 0;
}

void observePuzzleProgress(uint8_t current, uint8_t& previous, uint8_t target) {
  if (previous == 255) {
    previous = current;
    return;
  }
  if (current == previous) return;

  if (current > previous) {
    if (current >= target) setGameFeedback("HOTOVO!");
    else if (current + 1 >= target) setGameFeedback("SKORO!");
    else setGameFeedback("DOBRE!");
    effects.play(current + 1 >= target ? BeepPattern::Almost : BeepPattern::Ok);
  } else {
    if (previous + 1 >= target) setGameFeedback("SKORO!");
    else setGameFeedback("ZKUS JINAK");
    effects.play(BeepPattern::Error);
  }
  previous = current;
}

uint32_t remainingSec() {
  const uint32_t total = (uint32_t)settings.gameMinutes * 60UL;
  const uint32_t elapsed = (millis() - gameStartedAt) / 1000UL;
  return elapsed >= total ? 0 : total - elapsed;
}

void startGame() {
  applyDifficultyDefaults();
  generateFinalCode();
  switchesPuzzle.begin(settings.difficulty);
  mazePuzzle.begin(settings.difficulty);
  wiresPuzzle.begin(settings.difficulty);
  io.allOff();
  effects.setMode(EffectMode::Game);
  phase = GamePhase::Switches;
  screen = AppScreen::Game;
  gameStartedAt = millis();
  armStartedAt = 0;
  resetGameFeedbackCounters();
  lcd.show("REAKTOR ALARM", "ZACHRAN LAB");
  lastLcdAt = millis() + 1400;
  effects.play(BeepPattern::Ok);
}

void enterWin() {
  screen = AppScreen::Win;
  io.allOff();
  io.set(OUT_GOAL_GREEN, true);
  io.set(OUT_START_GREEN, true);
  effects.setMode(EffectMode::Win);
  effects.play(BeepPattern::Win);
  lcd.show("REAKTOR OK", "LAB ZACHRANEN");
}

void enterFail(const char* reason) {
  screen = AppScreen::Fail;
  effects.setMode(EffectMode::Fail);
  effects.play(BeepPattern::Fail);
  lcd.show("SELHANI JADRA", reason);
}

void showCodePart(uint8_t part) {
  char msg[17];
  snprintf(msg, sizeof(msg), "KOD CAST %u", part + 1);
  char digits[3] = {finalCode[part * 2], finalCode[part * 2 + 1], '\0'};
  lcd.show(msg, digits);
  effects.play(BeepPattern::PuzzleDone);
  lastLcdAt = millis() + 900;
}

void tickGame() {
  if (remainingSec() == 0) {
    enterFail("CAS VYPRSEL");
    return;
  }

  switch (phase) {
    case GamePhase::Switches:
      observePuzzleProgress(switchesPuzzle.correctCount(io), lastSwitchCorrect, 5);
      if (switchesPuzzle.update(io)) {
        showCodePart(0);
        phase = GamePhase::Maze;
        lastMazeCorrect = 255;
        lastLcdAt = millis() + 900;
      }
      break;
    case GamePhase::Maze:
      observePuzzleProgress(mazePuzzle.correctCount(io), lastMazeCorrect, 6);
      if (mazePuzzle.update(io)) {
        showCodePart(1);
        phase = GamePhase::Wires;
        lastWireCorrect = 255;
        lastLcdAt = millis() + 900;
      }
      break;
    case GamePhase::Wires:
      observePuzzleProgress(wiresPuzzle.correctCount(io), lastWireCorrect, 6);
      if (wiresPuzzle.update(io)) {
        showCodePart(2);
        phase = GamePhase::FinalSequence;
        lcd.show("FINALNI SEK.", "STISKNI ARM");
        lastLcdAt = millis() + 1200;
      }
      break;
    case GamePhase::FinalSequence:
      if (armStartedAt == 0 && io.fell(IN_ARM)) {
        armStartedAt = millis();
        lcd.show("ARM AKTIVNI", "STISKNI STAB");
        effects.play(BeepPattern::Ok);
      }
      if (armStartedAt > 0 && io.active(IN_STABILIZE) && millis() - armStartedAt <= ARM_WINDOW_MS) {
        phase = GamePhase::FinalCode;
        screen = AppScreen::CodeEntry;
        lcd.show("STABILIZACE", "ZADEJ KOD");
        lastLcdAt = millis() + 900;
        lcd.codeEntry(enteredCode, enteredLen, 6, false);
      } else if (armStartedAt > 0 && millis() - armStartedAt > ARM_WINDOW_MS) {
        armStartedAt = 0;
        lcd.show("SKORO!", "ZNOVU ARM");
        effects.play(BeepPattern::Almost);
      }
      break;
    case GamePhase::FinalCode:
      screen = AppScreen::CodeEntry;
      break;
  }
}

void tickCodeEntry(char key) {
  if (!key) return;
  if (key == '*') {
    if (enteredLen > 0) enteredLen--;
    enteredCode[enteredLen] = '\0';
    effects.play(BeepPattern::Click);
  } else if (key == '#') {
    if (enteredLen == 6 && strcmp(enteredCode, finalCode) == 0) enterWin();
    else {
      enteredLen = 0;
      enteredCode[0] = '\0';
      effects.play(BeepPattern::Error);
      lcd.show("SKORO!", "KOD NESEDI");
      return;
    }
  } else if (key >= '0' && key <= '9' && enteredLen < 6) {
    enteredCode[enteredLen++] = key;
    enteredCode[enteredLen] = '\0';
    effects.play(BeepPattern::Click);
  }
  lcd.codeEntry(enteredCode, enteredLen, 6, false);
}

void lcdGameMessage(const char* message) {
  lcd.timeScreen(remainingSec(), message);
}

void drawGameStatus() {
  if (millis() < lastLcdAt || millis() - lastLcdAt < LCD_REFRESH_MS) return;
  lastLcdAt = millis();
  if (gameFeedbackUntil && millis() < gameFeedbackUntil) {
    lcdGameMessage(gameFeedback);
    return;
  }
  if (gameFeedbackUntil && millis() >= gameFeedbackUntil) {
    gameFeedbackUntil = 0;
    gameFeedback[0] = '\0';
  }
  const uint8_t textPage = (millis() / 3000UL) % 3;

  if (phase == GamePhase::Switches) {
    char line[17];
    if (textPage == 0) {
      snprintf(line, sizeof(line), "PREP %u/5", switchesPuzzle.correctCount(io));
      lcdGameMessage(line);
    } else if (textPage == 1) {
      lcdGameMessage("OBNOV ENERGII");
    } else {
      lcdGameMessage("S1-S5 DO POZIC");
    }
  } else if (phase == GamePhase::Maze) {
    char line[17];
    if (textPage == 0) {
      snprintf(line, sizeof(line), "LAB %u/6", mazePuzzle.correctCount(io));
      lcdGameMessage(line);
    } else if (textPage == 1) {
      lcdGameMessage("NAJDI CESTU");
    } else {
      lcdGameMessage("TOK CHLADIVA");
    }
  } else if (phase == GamePhase::Wires) {
    char line[17];
    if (textPage == 0) {
      snprintf(line, sizeof(line), "KABELY %u/6", wiresPuzzle.correctCount(io));
      lcdGameMessage(line);
    } else if (textPage == 1) {
      lcdGameMessage("PREPOJ TOKY");
    } else {
      lcdGameMessage("SLEDUJ LED");
    }
  } else if (phase == GamePhase::FinalSequence) {
    if (armStartedAt == 0) {
      if (textPage == 0) lcdGameMessage("STISKNI ARM");
      else if (textPage == 1) lcdGameMessage("JADRO CEKA");
      else lcdGameMessage("PRIPRAV STAB");
    } else {
      uint32_t leftMs = ARM_WINDOW_MS - (millis() - armStartedAt);
      char line[17];
      snprintf(line, sizeof(line), "STAB DO %lus", leftMs / 1000UL);
      lcdGameMessage(line);
    }
  }
}

void drawServiceInputs() {
  const int8_t step = encoder.takeSteps();
  if (step) inputTestIndex = wrapIndex(inputTestIndex, step, INPUT_COUNT);
  char top[17];
  char bottom[17];
  snprintf(top, sizeof(top), "IN %02u/%02u", inputTestIndex + 1, INPUT_COUNT);
  snprintf(bottom, sizeof(bottom), "%s %s", INPUT_NAMES[inputTestIndex], io.input((InputId)inputTestIndex) == LOW ? "LOW" : "HIGH");
  lcd.show(top, bottom);
}

void resetMazeTest() {
  mazeTestIndex = 0;
  mazeTestLastAt = 0;
  mazeTestShowLedName = false;
  io.allOff();
}

void runMazeTest() {
  if (millis() - mazeTestLastAt >= 700) {
    mazeTestLastAt = millis();
    io.allOff();
    const LedTestStep& step = MAZE_TEST_STEPS[mazeTestIndex];
    io.set(step.output, true);

    char top[17];
    snprintf(top, sizeof(top), "BLUD LED %02u/%02u", mazeTestIndex + 1, MAZE_TEST_STEP_COUNT);
    lcd.show(top, step.label);

    mazeTestIndex = (mazeTestIndex + 1) % MAZE_TEST_STEP_COUNT;
    mazeTestShowLedName = true;
    return;
  }

  if (millis() - mazeTestLastAt < 350 && mazeTestShowLedName) return;
  mazeTestShowLedName = false;

  char bottom[17];
  snprintf(bottom, sizeof(bottom), "L:%c%c%c%c%c%c",
           io.input(IN_L1) == LOW ? 'L' : 'H',
           io.input(IN_L2) == LOW ? 'L' : 'H',
           io.input(IN_L3) == LOW ? 'L' : 'H',
           io.input(IN_L4) == LOW ? 'L' : 'H',
           io.input(IN_L5) == LOW ? 'L' : 'H',
           io.input(IN_L6) == LOW ? 'L' : 'H');
  lcd.show("BLUD VSTUPY", bottom);
}

void resetKeypadTest() {
  keypadTestIndex = 0;
  keypadTestMessageUntil = 0;
  keypadTestLast = 0;
  keypadTestLastOk = true;
  keypadTestComplete = false;
}

void drawKeypadExpected() {
  char top[17];
  char bottom[17];
  snprintf(top, sizeof(top), "KLAV %02u/%02u", keypadTestIndex + 1, KEYPAD_TEST_COUNT);
  snprintf(bottom, sizeof(bottom), "STISKNI: %c", KEYPAD_TEST_SEQUENCE[keypadTestIndex]);
  lcd.show(top, bottom);
}

void runKeypadTest(char key) {
  if (keypadTestMessageUntil && millis() < keypadTestMessageUntil) {
    if (keypadTestComplete) {
      lcd.show("KLAVESNICE", "VSE OK");
      return;
    }
    char top[17];
    char bottom[17];
    snprintf(top, sizeof(top), "%s", keypadTestLastOk ? "KLAVESA OK" : "KLAVESA CHYBA");
    if (keypadTestLastOk) {
      snprintf(bottom, sizeof(bottom), "DOSTAL: %c", keypadTestLast);
    } else {
      snprintf(bottom, sizeof(bottom), "CEK %c DOST %c", KEYPAD_TEST_SEQUENCE[keypadTestIndex], keypadTestLast);
    }
    lcd.show(top, bottom);
    return;
  }

  if (keypadTestMessageUntil && millis() >= keypadTestMessageUntil) {
    keypadTestMessageUntil = 0;
    if (keypadTestComplete) {
      keypadTestComplete = false;
      keypadTestIndex = 0;
    }
  }

  if (key) {
    keypadTestLast = key;
    keypadTestLastOk = key == KEYPAD_TEST_SEQUENCE[keypadTestIndex];
    keypadTestMessageUntil = millis() + (keypadTestLastOk ? 450 : 900);
    effects.play(keypadTestLastOk ? BeepPattern::Ok : BeepPattern::Error);
    if (keypadTestLastOk) {
      keypadTestIndex++;
      if (keypadTestIndex >= KEYPAD_TEST_COUNT) {
        keypadTestComplete = true;
        keypadTestMessageUntil = millis() + 1200;
      }
    }
    return;
  }

  drawKeypadExpected();
}

void drawI2cScan() {
  uint8_t addresses[16];
  const uint8_t count = io.scanI2c(addresses, 16);
  char top[17];
  snprintf(top, sizeof(top), "I2C NALEZ %u", count);
  char bottom[17] = "";
  for (uint8_t i = 0; i < count && i < 4; i++) {
    char part[5];
    snprintf(part, sizeof(part), "%02X ", addresses[i]);
    strncat(bottom, part, sizeof(bottom) - strlen(bottom) - 1);
  }
  lcd.show(top, bottom);
}

void resetLedTest() {
  ledTestIndex = 0;
  ledTestLastAt = 0;
  io.allOff();
}

void runLedTestStep() {
  if (millis() - ledTestLastAt < 700) return;
  ledTestLastAt = millis();

  io.allOff();
  const LedTestStep& step = LED_TEST_STEPS[ledTestIndex];
  io.set(step.output, true);

  char top[17];
  snprintf(top, sizeof(top), "LED %02u/%02u", ledTestIndex + 1, LED_TEST_STEP_COUNT);
  lcd.show(top, step.label);

  ledTestIndex = (ledTestIndex + 1) % LED_TEST_STEP_COUNT;
}

void resetLedManualTest() {
  ledManualIndex = 0;
  io.allOff();
}

void runLedManualTest() {
  const int8_t stepMove = encoder.takeSteps();
  if (stepMove) ledManualIndex = wrapIndex(ledManualIndex, stepMove, LED_TEST_STEP_COUNT);

  io.allOff();
  const LedTestStep& step = LED_TEST_STEPS[ledManualIndex];
  io.set(step.output, true);

  char top[17];
  snprintf(top, sizeof(top), "LED %02u/%02u", ledManualIndex + 1, LED_TEST_STEP_COUNT);
  lcd.show(top, step.label);
}

void runShortEffectStep() {
  static uint8_t fx = 0;
  static uint32_t last = 0;
  const OutputId outputs[] = {OUT_VIBRATION, OUT_SMOKE_FAN, OUT_SIREN, OUT_BEEPER};
  if (millis() - last < 600) return;
  last = millis();
  for (uint8_t i = 0; i < 4; i++) io.set(outputs[i], false);
  io.set(outputs[fx], true);
  fx = (fx + 1) % 4;
}

void resetPowerManualTest() {
  powerManualIndex = 0;
  for (uint8_t i = 0; i < POWER_TEST_STEP_COUNT; i++) {
    powerManualOn[i] = false;
    io.set(POWER_TEST_STEPS[i].output, false);
  }
}

void applyPowerManualOutputs() {
  for (uint8_t i = 0; i < POWER_TEST_STEP_COUNT; i++) {
    io.set(POWER_TEST_STEPS[i].output, powerManualOn[i]);
  }
}

void runPowerManualTest(bool toggle) {
  const int8_t stepMove = encoder.takeSteps();
  if (stepMove) powerManualIndex = wrapIndex(powerManualIndex, stepMove, POWER_TEST_STEP_COUNT);

  if (toggle) {
    powerManualOn[powerManualIndex] = !powerManualOn[powerManualIndex];
    effects.play(powerManualOn[powerManualIndex] ? BeepPattern::Ok : BeepPattern::Click);
  }

  applyPowerManualOutputs();

  char top[17];
  char bottom[17];
  snprintf(top, sizeof(top), "PWR %02u/%02u %s", powerManualIndex + 1, POWER_TEST_STEP_COUNT, powerManualOn[powerManualIndex] ? "ON" : "OFF");
  snprintf(bottom, sizeof(bottom), "%s", POWER_TEST_STEPS[powerManualIndex].label);
  lcd.show(top, bottom);
}

void handleMenuMove(uint8_t& index, uint8_t count) {
  const int8_t step = encoder.takeSteps();
  if (step) index = wrapIndex(index, step, count);
}

void tickMenus(char key) {
  const bool encoderClick = encoder.takeClick();
  const bool encoderBack = encoder.takeBack();
  const bool click = encoderClick || key == '#';
  const bool back = encoderBack || key == '*';

  if (screen == AppScreen::MainMenu) {
    handleMenuMove(mainMenuIndex, MAIN_MENU_COUNT);
    lcd.menu("HLAVNI MENU", MAIN_MENU[mainMenuIndex]);
    if (click) {
      if (mainMenuIndex == 0) {
        difficultyIndex = (uint8_t)settings.difficulty;
        screen = AppScreen::DifficultyMenu;
      }
      else if (mainMenuIndex == 1) screen = AppScreen::SettingsMenu;
      else if (mainMenuIndex == 2) screen = AppScreen::ServiceMenu;
      else screen = AppScreen::Info;
    }
  } else if (screen == AppScreen::DifficultyMenu) {
    handleMenuMove(difficultyIndex, DIFF_MENU_COUNT);
    lcd.menu("OBTIZNOST", DIFF_MENU[difficultyIndex]);
    if (back) screen = AppScreen::MainMenu;
    if (click) {
      settings.difficulty = (Difficulty)difficultyIndex;
      startGame();
    }
  } else if (screen == AppScreen::SettingsMenu) {
    handleMenuMove(settingsIndex, SETTINGS_MENU_COUNT);
    lcd.menu("NASTAVENI", SETTINGS_MENU[settingsIndex]);
    if (back) screen = AppScreen::MainMenu;
    if (click) {
      if (settingsIndex == 0) {
        settings.gameMinutes += 5;
        if (settings.gameMinutes > 60) settings.gameMinutes = 5;
      } else if (settingsIndex == 1) {
        screen = AppScreen::MathMenu;
      } else if (settingsIndex == 2) settings.soundEnabled = !settings.soundEnabled;
      else if (settingsIndex == 3) settings.smokeEnabled = !settings.smokeEnabled;
      else if (settingsIndex == 4) settings.vibrationEnabled = !settings.vibrationEnabled;
      else screen = AppScreen::MainMenu;
    }
  } else if (screen == AppScreen::MathMenu) {
    handleMenuMove(mathIndex, MATH_MENU_COUNT);
    lcd.menu("MATEMATIKA", MATH_MENU[mathIndex]);
    if (back || click) {
      settings.mathMode = (MathMode)mathIndex;
      screen = AppScreen::SettingsMenu;
    }
  } else if (screen == AppScreen::ServiceMenu) {
    handleMenuMove(serviceIndex, SERVICE_MENU_COUNT);
    lcd.menu("SERVIS", SERVICE_MENU[serviceIndex]);
    if (back) screen = AppScreen::MainMenu;
    if (click) {
      if (serviceIndex == 0) screen = AppScreen::ServiceInputs;
      else if (serviceIndex == 1) {
        resetMazeTest();
        lcd.show("TEST BLUDISTE", "LED+L1-L6");
        screen = AppScreen::ServiceMazeTest;
      }
      else if (serviceIndex == 2) {
        resetKeypadTest();
        lcd.show("TEST KLAVES", "START");
        screen = AppScreen::ServiceKeypadTest;
      }
      else if (serviceIndex == 3) screen = AppScreen::ServiceI2c;
      else if (serviceIndex == 4) {
        resetLedTest();
        lcd.show("TEST LED", "1x/DCLK ZPET");
        screen = AppScreen::ServiceLedTest;
      } else if (serviceIndex == 5) {
        resetLedManualTest();
        lcd.show("LED MANUAL", "OTOC = VYBER");
        screen = AppScreen::ServiceLedManualTest;
      } else if (serviceIndex == 6) {
        io.allOff();
        lcd.show("TEST EFEKTU", "1x/DCLK ZPET");
        screen = AppScreen::ServiceEffectTest;
      }
      else if (serviceIndex == 7) {
        resetPowerManualTest();
        lcd.show("POWER MANUAL", "#/1x = TOGGLE");
        screen = AppScreen::ServicePowerManualTest;
      }
      else if (serviceIndex == 8) screen = AppScreen::MainMenu;
    }
  } else if (screen == AppScreen::ServiceInputs) {
    drawServiceInputs();
    if (encoderClick) inputTestIndex = wrapIndex(inputTestIndex, 1, INPUT_COUNT);
    if (encoderBack || key == '*') screen = AppScreen::ServiceMenu;
  } else if (screen == AppScreen::ServiceMazeTest) {
    runMazeTest();
    if (encoderBack || encoderClick || key == '*') {
      io.allOff();
      screen = AppScreen::ServiceMenu;
    }
  } else if (screen == AppScreen::ServiceKeypadTest) {
    runKeypadTest(key);
    if (encoderBack || encoderClick) screen = AppScreen::ServiceMenu;
  } else if (screen == AppScreen::ServiceI2c) {
    drawI2cScan();
    if (back || click) screen = AppScreen::ServiceMenu;
  } else if (screen == AppScreen::ServiceLedTest) {
    runLedTestStep();
    if (back || click) {
      io.allOff();
      screen = AppScreen::ServiceMenu;
    }
  } else if (screen == AppScreen::ServiceLedManualTest) {
    runLedManualTest();
    if (encoderBack || encoderClick || key == '*') {
      io.allOff();
      screen = AppScreen::ServiceMenu;
    }
  } else if (screen == AppScreen::ServiceEffectTest) {
    runShortEffectStep();
    if (back || click) {
      io.allOff();
      screen = AppScreen::ServiceMenu;
    }
  } else if (screen == AppScreen::ServicePowerManualTest) {
    runPowerManualTest(click);
    if (encoderBack || key == '*') {
      resetPowerManualTest();
      screen = AppScreen::ServiceMenu;
    }
  } else if (screen == AppScreen::Info) {
    lcd.show(FW_NAME, FW_VERSION);
    if (back || click) screen = AppScreen::MainMenu;
  }
}

void bootSequence() {
  lcd.show("Hanz LAB26", FW_VERSION);
  Serial.println(F("Hanz LAB26 boot"));
  i2cOk = io.allExpectedPresent();
  if (i2cOk) {
    lcd.show("I2C TEST", "PASS");
  } else {
    lcd.show("I2C TEST", "FAIL SERVIS");
    Serial.println(F("I2C FAIL: check LCD/MCP addresses 0x20-0x23,0x27"));
  }
  effects.play(i2cOk ? BeepPattern::BootOk : BeepPattern::BootFail);
  screen = AppScreen::MainMenu;
  lastLcdAt = 0;
}

void serialDebug() {
  if (millis() - lastSerialAt < SERIAL_LOG_MS) return;
  lastSerialAt = millis();
  Serial.print(F("screen="));
  Serial.print((uint8_t)screen);
  Serial.print(F(" phase="));
  Serial.print((uint8_t)phase);
  Serial.print(F(" i2c="));
  Serial.print(i2cOk ? F("PASS") : F("FAIL"));
  Serial.print(F(" rem="));
  Serial.println(screen == AppScreen::Game ? remainingSec() : 0);
}

void setup() {
  Serial.begin(115200);
  delay(50);
  io.begin();
  lcd.begin();
  effects.begin(io);
  encoder.begin(io);
  bootSequence();
}

void loop() {
  io.poll();
  encoder.update(io);
  const char key = keypad.update(io);
  if (screen != AppScreen::ServicePowerManualTest) {
    effects.tick(io, settings, screen == AppScreen::Game || screen == AppScreen::CodeEntry ? remainingSec() : 9999);
  }

  if (screen == AppScreen::Game) {
    tickGame();
    drawGameStatus();
  } else if (screen == AppScreen::CodeEntry) {
    tickCodeEntry(key);
  } else if (screen == AppScreen::Win || screen == AppScreen::Fail) {
    if (encoder.takeClick() || encoder.takeBack() || key == '*') {
      io.allOff();
      effects.setMode(EffectMode::Idle);
      screen = AppScreen::MainMenu;
    }
  } else {
    tickMenus(key);
  }

  serialDebug();
  yield();
}

# CHANGELOG

## v0.1.2 - 2026-06-11

Pridano:
- Aktivni beeper je potvrzeny cilovy hardware.
- Doplneny neblokujici rytmicke beeper patterny:
  - `Click`
  - `Ok`
  - `Almost`
  - `Error`
  - `PuzzleDone`
  - `Win`
  - `Fail`
  - `BootOk`
  - `BootFail`
- Herni udalosti pouzivaji pojmenovane zvuky misto samotnych dlouhych pipnuti.
- Dokument `BEEPER_MELODIES.md` popisuje aktualni stav firmware a omezeni aktivniho beeperu.
- Dokument `GAME_IMPROVEMENTS.md` je odsouhlasen jako navrh pro oziveni hry.
- Dokument `MATH_TASKS_DESIGN.md` je odsouhlasen jako navrh matematickych ukolu.

Build:
- Arduino IDE CLI build PASS.

## v0.1.1 - 2026-06-10

Změněno:
- Hardware mapa aktualizována podle `LAB_RESCUE_FINAL_PINOUT.md` / `REV-FINAL-1`.
- Doplněn vstup `L6`.
- Přesunuty vstupy `W1-W6` podle finálního MCP rozložení.
- Přesunuty keypad řádky/sloupce a enkodér podle finálního MCP #2 pinoutu.
- `START GREEN` a `GOAL GREEN` jsou ošetřeny jako společný výstup MCP #4 GPA0.
- Přidán výstup `WARNING LED STRIP` na MCP #4 GPA3.
- `LAB5 GREEN/RED` přesunuty na MCP #2 GPB6/GPB7.

Build:
- Arduino IDE CLI build PASS.

## v0.1.0 - 2026-06-09

Přidáno:
- PlatformIO konfigurace pro NodeMCU ESP8266.
- Arduino IDE kompatibilní sketch `code.ino`.
- MCP23017 hardware mapa.
- I/O manager pro MCP23017 přes `Wire`.
- LCD UI wrapper.
- Encoder input.
- Keypad input.
- EffectsController.
- PuzzleSwitches, PuzzleMaze, PuzzleWires.
- Základní hratelný stavový automat.
- Servisní menu.
- Dokumentace a build report.

Opraveno:
- Kompatibilita LCD wrapperu s variantou knihovny, která používá `begin()` místo `init()`.

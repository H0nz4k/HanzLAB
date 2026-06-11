# BUILD REPORT

## 2026-06-11 - v0.1.2 active beeper + approved game/math direction

Command:

```powershell
& "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe" compile --fqbn esp8266:esp8266:nodemcuv2 "C:\Users\Honzák\Desktop\POZNAMKY\Projekty\hra_codex\HanzLAB26v1_1\code"
```

Result:

PASS

Memory:
- RAM: `31388 / 80192 bytes` (39%)
- IRAM: `60475 / 65536 bytes` (92%)
- Flash code: `251212 / 1048576 bytes` (23%)

Notes:
- Firmware version increased to `0.1.2`.
- Active beeper is confirmed as the target hardware.
- Added non-blocking rhythmic beeper patterns for click, OK, almost, error, puzzle done, win, fail and boot result.
- `GAME_IMPROVEMENTS.md` accepted as the direction for game atmosphere and future lively effects.
- `MATH_TASKS_DESIGN.md` accepted as the direction for math tasks and final-code generation.

## 2026-06-10 - REV-FINAL-1 pinout update

Příkaz:

```powershell
& "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe" compile --fqbn esp8266:esp8266:nodemcuv2 "C:\Users\Honzák\Desktop\POZNAMKY\Projekty\hra_codex\HanzLAB26v1_1\code"
```

Výsledek:

PASS

Poznámka:
- `HardwareMap.h` je aktualizovaný podle `LAB_RESCUE_FINAL_PINOUT.md`.
- Firmware verze zvýšena na `0.1.1`.
- Ověřeno po doplnění `L6`, přesunu keypad/encoder pinů a přidání `WARNING LED STRIP`.
- Hlavní firmware je nyní přímo v `code.ino`, aby byl přehledný při otevření v Arduino IDE.
- Odstraněna závislost na externí knihovně `LiquidCrystal_I2C`; LCD běží přes vlastní PCF8574 driver ve `src/LcdUi.cpp`.
- Encoder ovládání: 1x stisk = potvrdit, rychlý dvojstisk = zpět, rotace = pohyb v menu.
- Přidán servisní `TEST KLAVES` pro sekvenci `1 2 3 4 5 6 7 8 9 * 0 #`.
- Opraveno rotování menu přes robustní wrap index.
- `TEST VSTUPU`: rotace listuje vstupy, 1x stisk posune na další, dvojstisk jde zpět.
- Softwarově přemapovány reaktor/start výstupy: `REACTOR ORANGE` = MCP #4 GPA0, `REACTOR RED` = MCP #4 GPA1, `START+GOAL` = MCP #4 GPA2.
- Přidán servisní `LED MANUAL`, kde enkodér listuje LED a svítí vždy jen vybraná položka.
- Přidán servisní `POWER MANUAL` pro ruční ON/OFF test MCP #4 GPA3-GPA7: warning strip, beeper, sirena, kour/fan, vibrace.
- Přidány herní LCD hlášky a postupové instrukce pro přepínače, bludiště, kabely a ARM/STABILIZE.
- Přidán krátký herní komentátor: `DOBRE!`, `SKORO!`, `ZKUS JINAK`, reakce na špatný kód a ARM timeout.

## 2026-06-09 02:22

Příkaz:

```powershell
& "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe" compile --fqbn esp8266:esp8266:nodemcuv2 "C:\Users\Honzák\Desktop\POZNAMKY\Projekty\hra_codex\HanzLAB26v1_1\code"
```

Výsledek:

PASS

Cílové prostředí:
- `esp8266:esp8266:nodemcuv2`
- ESP8266 core `3.1.2`

Použité knihovny:
- `Wire`
- `Arduino-LiquidCrystal-I2C-library-master`

Poznámka:
- První build selhal, protože použitá LCD knihovna nemá metodu `init()`.
- Oprava: `LcdUi::begin()` nyní podporuje variantu knihovny s `begin()` i variantu s `init()`.

## PlatformIO

Příkaz:

```bash
platformio run
```

Výsledek:

NEPROVEDENO

Důvod:
- `platformio` ani `pio` nejsou v PATH.
- `platformio.ini` je připravený pro pozdější použití.

# LAB RESCUE / Hanz LAB26

Aktualni firmware: `0.1.2`

Stav `0.1.2`:
- aktivni beeper je podporovany jako cilovy hardware,
- zvuky jsou resene rytmickymi ON/OFF patterny,
- `GAME_IMPROVEMENTS.md` je schvaleny smer pro oziveni hry,
- `MATH_TASKS_DESIGN.md` je schvaleny smer pro matematicke ukoly.

Firmware pro fyzický escape-room panel „Záchrana laboratoře“.

Hardware:
- NodeMCU ESP8266
- 4x MCP23017 přes I2C
- LCD 16x2 I2C `0x27`
- rotační enkodér
- keypad 3x4
- LED indikace
- efekty přes ULN2803A

Pinout:
- zdroj: `C:\Users\Honzák\Desktop\POZNAMKY\Projekty\hra_codex\LAB_RESCUE_FINAL_PINOUT.md`
- revize: `REV-FINAL-1`
- LED odpory podle finálního pinoutu: `220R`

Hlavní finální mapování:
- `L6` je MCP #1 GPB5.
- `W1/W2` jsou MCP #1 GPB6/GPB7.
- `W3-W6` jsou MCP #2 GPA0-GPA3.
- Keypad řádky jsou MCP #2 GPA4-GPA7.
- Keypad sloupce jsou MCP #2 GPB0-GPB2.
- Enkodér je MCP #2 GPB3-GPB5.
- `LAB5 GREEN/RED` jsou MCP #2 GPB6/GPB7.
- MCP #4 reaktor/start výstupy jsou softwarově přemapované podle reálně zapájeného panelu.
- Aktuálně: `REACTOR ORANGE` = MCP #4 GPA0, `REACTOR RED` = MCP #4 GPA1, `START GREEN + GOAL GREEN` = MCP #4 GPA2.
- MCP #4 GPA3 je `WARNING LED STRIP`.

## Build přes Arduino IDE

Projekt lze otevřít v Arduino IDE jako sketch:

`code.ino`

Hlavní firmware je přímo v `code.ino`. Pomocné moduly zůstávají ve složce `src/`.

Firmware už nepotřebuje externí knihovnu `LiquidCrystal_I2C`; LCD 16x2 I2C je řízené přímo přes `Wire`.

Vyber desku:

`NodeMCU 1.0 (ESP-12E Module)`

Ověřený build příkaz přes Arduino IDE CLI:

```powershell
& "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe" compile --fqbn esp8266:esp8266:nodemcuv2 "C:\Users\Honzák\Desktop\POZNAMKY\Projekty\hra_codex\HanzLAB26v1_1\code"
```

Stav: PASS.

## Build přes PlatformIO

Je připravený `platformio.ini`.

```bash
platformio run
```

V aktuálním systému není `platformio` v PATH, proto byl ověřen build přes Arduino IDE CLI.

## Ovládání

- Encoder doprava: pohyb v menu dolů
- Encoder doleva: pohyb v menu nahoru
- Encoder 1x stisk: potvrzení / vstup do položky
- Encoder rychlý dvojstisk do 350 ms: zpět
- Keypad `*`: zpět / mazání
- Keypad `#`: potvrzení
- Číslice: zadání finálního kódu

Pokud bude po fyzickém testu směr opačný, změň v `src/config.h` hodnotu:

```cpp
constexpr bool ENCODER_REVERSE_MENU_DIRECTION = true;
```

Výchozí cíl je: doprava = dolů, doleva = nahoru.

Výběr v menu rotuje:
- za poslední položkou následuje první
- před první položkou je poslední

## Menu

Hlavní menu:
- `START HRY`
- `NASTAVENI`
- `SERVIS`
- `INFO`

`START HRY`:
- `EASY`
- `MEDIUM`
- `HARD`

`NASTAVENI`:
- `CAS HRY`
- `MATEMATIKA`
- `ZVUK`
- `KOUR`
- `VIBRACE`
- `ZPET`

`MATEMATIKA`:
- `VYPNUTO`
- `8 LET`
- `10 LET`
- `12 LET`
- `14 LET`

`SERVIS`:
- `TEST VSTUPU`
- `TEST KLAVES`
- `I2C SCAN`
- `TEST LED`
- `LED MANUAL`
- `TEST EFEKTU`
- `POWER MANUAL`
- `ZPET`

`TEST KLAVES`:
- postupně očekává `1 2 3 4 5 6 7 8 9 * 0 #`
- na LCD ukáže očekávanou klávesu
- po stisku ukáže `KLAVESA OK` nebo `KLAVESA CHYBA`
- po dokončení celé sekvence ukáže `KLAVESNICE / VSE OK`
- z testu odejdeš stiskem enkodéru nebo dvojstiskem enkodéru

`TEST VSTUPU`:
- otočení doprava/doleva listuje další/předchozí vstup
- 1x stisk enkodéru posune na další vstup
- dvojstisk enkodéru nebo `*` odejde zpět do servisu
- na LCD se ukazuje číslo vstupu, název a stav `LOW/HIGH`

`LED MANUAL`:
- otočením enkodéru vybíráš konkrétní LED
- na LCD se ukáže číslo a název LED
- svítí vždy jen aktuálně vybraná LED
- 1x stisk, dvojstisk nebo `*` odejde zpět do servisu

`POWER MANUAL`:
- ručně testuje výkonové výstupy MCP #4 GPA3-GPA7
- otočením enkodéru vybíráš výstup
- 1x stisk enkodéru nebo `#` přepne vybraný výstup ON/OFF
- dvojstisk enkodéru nebo `*` odejde zpět a vypne všechny power výstupy v testu
- položky: `WARNING STRIP`, `BEEPER`, `SIRENA`, `KOUR + FAN`, `VIBRACE`

`INFO`:
- název firmwaru
- verze firmwaru

## Hra

Aktuální verze obsahuje:
- boot obrazovku `Hanz LAB26`
- I2C test
- hlavní menu
- nastavení
- servisní menu
- čtení MCP vstupů
- ovládání MCP výstupů
- puzzle přepínačů S1-S5
- puzzle labyrintu L1-L6
- puzzle kabelů W1-W6
- ARM/STABILIZE sekvenci
- zadání šestimístného kódu
- WIN/FAIL efekty
- herní LCD hlášky pro fáze energie, bludiště, kabelů a ARM sekvence

Během hry LCD střídá stav a instrukce:
- přepínače: `PREP x/5`, `OBNOV ENERGII`, `S1-S5 DO POZIC`
- bludiště: `LAB x/6`, `NAJDI CESTU`, `TOK CHLADIVA`
- kabely: `KABELY x/6`, `PREPOJ TOKY`, `SLEDUJ LED`
- finále: `STISKNI ARM`, `JADRO CEKA`, `PRIPRAV STAB`, potom odpočet pro `STABILIZE`

Krátké reakce během řešení:
- při zlepšení postupu: `DOBRE!`
- když chybí poslední krok: `SKORO!`
- při zhoršení stavu: `ZKUS JINAK` nebo `SKORO!`
- při špatném kódu: `SKORO! / KOD NESEDI`
- při ARM timeoutu: `SKORO! / ZNOVU ARM`

## Struktura

- `src/HardwareMap.h` mapování fyzických MCP pinů
- `src/IOExpanderManager.*` MCP23017 I/O vrstva
- `src/LcdUi.*` LCD wrapper
- `src/EncoderInput.*` enkodér
- `src/KeypadInput.*` keypad
- `src/Puzzles.*` puzzle logika
- `src/EffectsController.*` efekty
- `code.ino` stavový automat aplikace a `setup()` / `loop()`

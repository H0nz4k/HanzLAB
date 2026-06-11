# NIGHT SUMMARY - LAB RESCUE

## Hotovo

- Vytvořen builditelný Arduino/PlatformIO projekt.
- Implementována MCP23017 I/O vrstva.
- Implementováno LCD UI, enkodér, keypad a efekty.
- Implementována první hratelná smyčka hry.
- Implementováno servisní menu.
- Arduino IDE CLI build úspěšně prošel.
- Doplněna dokumentace.

## Změněné soubory

- `code.ino`
- `platformio.ini`
- `src/config.h`
- `src/HardwareMap.h`
- `src/IOExpanderManager.*`
- `src/LcdUi.*`
- `src/EncoderInput.*`
- `src/KeypadInput.*`
- `src/EffectsController.*`
- `src/Puzzles.*`
- `code.ino`
- `README.md`
- `BUILD_REPORT.md`
- `DEVELOPMENT_LOG.md`
- `CHANGELOG.md`
- `TODO.md`
- `ASSUMPTIONS.md`
- `TEST_PLAN.md`
- `VERSION.md`

## Build

- PASS
- Příkaz: Arduino IDE `arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2`
- Hlavní výsledek: firmware se kompiluje pro NodeMCU ESP8266.

## Testy

- Otestováno: kompilace, linkování, dostupnost ESP8266 core a LCD knihovny.
- Bez hardwaru nebylo možné otestovat fyzické MCP adresy, keypad, enkodér, LED ani efekty.

## Verze

- Aktuální firmware verze: `0.1.1`
- Git commit hash: nedostupný
- Tag: nevznikl

## Známé problémy

- `git`, `platformio` a `pio` nejsou v PATH.
- Matematické úlohy nejsou zatím plně implementované.
- Fyzické mapování labyrintu L1-L6 a keypad pinů vyžaduje ověření na panelu.

## Předpoklady

- Vstupy MCP jsou aktivní LOW.
- Výstupy MCP spínají LED přes odpory a efekty výhradně přes ULN2803A.
- Šestimístný finální kód je vhodný i pro první hratelnou verzi.

## Nutné ověřit na fyzickém panelu

- I2C adresy `0x20`, `0x21`, `0x22`, `0x23`, `0x27`.
- Správný směr enkodéru.
- Správné pořadí keypad pinů.
- Bezpečné chování sirény, kouře a vibrací.
- Cílové kombinace puzzle.

## Doporučený další krok

- Nahrát firmware do NodeMCU, spustit servisní menu a postupně ověřit I2C, vstupy, LED a efekty.

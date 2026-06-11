# DEVELOPMENT LOG - LAB RESCUE

## 2026-06-10 - v0.1.1

### Cíl kroku

Sladit firmware s finálním zapojením `LAB_RESCUE_FINAL_PINOUT.md`.

### Změny

- Aktualizováno mapování vstupů MCP #1 a MCP #2.
- Doplněn vstup `L6`.
- Přesunuty keypad piny na GPA4-GPA7 / GPB0-GPB2.
- Přesunut enkodér na GPB3-GPB5.
- Aktualizováno mapování MCP #4 včetně společného `START GREEN + GOAL GREEN`.
- Přidán `WARNING LED STRIP`.
- Labyrint nyní vyhodnocuje L1-L6.

### Test / build

Příkaz:

```powershell
& "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe" compile --fqbn esp8266:esp8266:nodemcuv2 "C:\Users\Honzák\Desktop\POZNAMKY\Projekty\hra_codex\HanzLAB26v1_1\code"
```

Výsledek:

- PASS

### Problémy

- Bez fyzického panelu nelze ověřit reálný směr enkodéru, pořadí keypad membrány ani LED/efekty.

### Rozhodnutí / předpoklady

- Společný výstup `START GREEN + GOAL GREEN` se ve hře drží zapnutý během labyrintu a při výhře.
- `WARNING LED STRIP` se používá pro L6 chybu, nízký čas a FAIL.

### Další krok

Nahrát firmware do panelu a projít servisní test vstupů/výstupů podle finálního pinoutu.

## 2026-06-09 02:22 - v0.1.0

### Cíl kroku

Vytvořit první reálně builditelnou verzi firmwaru pro Arduino IDE / NodeMCU ESP8266 a finální MCP23017 zapojení.

### Změny

- Přidána PlatformIO konfigurace.
- Přidán Arduino IDE vstupní sketch `code.ino`.
- Vytvořena modulární struktura ve `src/`.
- Přidána MCP23017 I/O vrstva.
- Přidán LCD wrapper kompatibilní s aktuálně použitou knihovnou.
- Přidáno čtení enkodéru a keypad.
- Přidány puzzle moduly pro přepínače, labyrint a kabely.
- Přidán základní stavový automat hry.
- Přidány WIN/FAIL efekty a servisní menu.

### Test / build

Příkaz:

```powershell
& "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe" compile --fqbn esp8266:esp8266:nodemcuv2 "C:\Users\Honzák\Desktop\POZNAMKY\Projekty\hra_codex\HanzLAB26v1_1\code"
```

Výsledek:

- PASS

### Problémy

- `platformio` není v PATH.
- `git` není v PATH.
- První Arduino build selhal kvůli jiné variantě `LiquidCrystal_I2C`; opraveno kompatibilním inicializačním kódem.

### Rozhodnutí / předpoklady

- Firmware používá MCP23017 mapování z promptu.
- Matematika je v této verzi pouze nastavitelný režim, plná generace úloh bude další modul.

### Další krok

Ověřit na fyzickém panelu boot, I2C scan, vstupy, LED a bezpečné spínání efektů.

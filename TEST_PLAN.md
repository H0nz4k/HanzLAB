# TEST PLAN

## Test bez hardwaru

- Arduino build přes `arduino-cli compile`.
- Kontrola, že firmware linkuje pro `esp8266:esp8266:nodemcuv2`.
- Kontrola, že LCD knihovna je kompatibilní.

## Test s hardwarem

1. Zapnout panel a ověřit boot:
   - LCD: `Hanz LAB26`
   - Serial: boot log
2. Ověřit I2C test:
   - očekává se `0x20`, `0x21`, `0x22`, `0x23`, `0x27`
3. Ověřit servisní menu:
   - TEST VSTUPU pro S1-S5, ARM, STABILIZE, L1-L6, W1-W6
   - I2C SCAN
   - TEST LED
   - TEST EFEKTU
4. Spustit EASY hru:
   - splnit přepínače
   - splnit labyrint
   - splnit kabely
   - ARM + STABILIZE do 5 sekund
   - zadat finální kód
5. Ověřit FAIL:
   - nechat vypršet čas nebo zadat špatný kód

## Očekávané výsledky

- Efekty jsou po bootu OFF.
- Beeper krátce pípá jen časovaně.
- Siréna/kouř se zapínají pouze ve FAIL nebo krátkém servisním testu.
- WIN vypne nebezpečné efekty a zapne zelenou indikaci.

## Rizikové části

- Kompatibilita různých knihoven `LiquidCrystal_I2C`.
- Fyzické pořadí keypad pinů.
- Reálný směr enkodéru.
- MCP výstupy pro ULN efekty musí být ověřené před ostrým testem.
- Společný výstup `START GREEN + GOAL GREEN` na MCP #4 GPA0.
- `WARNING LED STRIP` na MCP #4 GPA3.

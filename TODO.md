# TODO

## TODO NOW

- Ověřit firmware na fyzickém panelu.
- Zkontrolovat skutečné pořadí pinů keypad membrány.
- Ověřit směr enkodéru a případně prohodit krokování.
- Doladit cílové kombinace S1-S5, L1-L6 a W1-W6 podle reálných pravidel.

## TODO NEXT

- Přidat plný `PuzzleMath` modul s úlohami 8/10/12/14 let.
- Přidat ukládání nastavení do EEPROM nebo LittleFS.
- Doplnit sériový simulační režim: `help`, `state`, `set`, `key`, `win`, `fail`.
- Rozšířit servisní menu o stránkovaný test keypad a encoder událostí.

## TODO LATER

- Přidat omezený počet pokusů o kód na HARD.
- Přidat detailnější penalizace za chyby podle obtížnosti.
- Přidat build-time Git hash, jakmile bude dostupný git.

## BLOCKED / NEEDS HARDWARE CHECK

- Přesná vazba grafiky labyrintu na L1-L6.
- Reálné chování kouřového modulu a sirény při servisním testu.
- Potvrzení, že LCD používá správnou adresu `0x27`.
- Potvrzení všech MCP adres `0x20`, `0x21`, `0x22`, `0x23`.

# ASSUMPTIONS

- Firmware cílí na `LAB_RESCUE_FINAL_PINOUT.md`, revize `REV-FINAL-1`, ne na starší 74HC165/74HC595 variantu ani starší MCP návrh.
- MCP vstupy jsou aktivní LOW s pull-up.
- Keypad řádky jsou MCP #2 GPA4-GPA7 jako výstupy, sloupce GPB0-GPB2 jako vstupy s pull-up.
- S5 CENTER znamená, že oba vstupy S5 LEFT a S5 RIGHT jsou HIGH.
- `START GREEN + GOAL GREEN` jsou jeden společný výstup; v reálném panelu jsou reaktor/start výstupy přemapované softwarově: `REACTOR ORANGE` = MCP #4 GPA0, `REACTOR RED` = MCP #4 GPA1, `START+GOAL` = MCP #4 GPA2.
- `WARNING LED STRIP` je MCP #4 GPA3 a firmware ho používá pro varování při L6 chybě, nízkém čase a FAIL.
- Přepínačová cílová kombinace je zatím firmwarem generovaná podle obtížnosti a musí se doladit podle fyzické hry.
- Labyrint L1-L6 je zatím modelovaný jako šest stavových vstupů, ne jako sekvenční trasování reálného bludiště.
- Kabely W1-W6 jsou vyhodnocené jako aktivní/nezapojené vstupy; přesné zkratové stavy fyzicky nelze rozlišit bez dalšího zapojení.
- Finální kód má v této verzi vždy 6 číslic a po splnění tří puzzle se hráčům ukazuje po dvojicích.
- Matematika je zatím nastavení režimu, plná generace matematických úloh je TODO.
- Servisní test LED a efektů je omezený časovaným krokováním, aby siréna/kouř nezůstaly dlouho zapnuté.
- Git není v aktuálním PATH, proto nebylo možné provést commit.

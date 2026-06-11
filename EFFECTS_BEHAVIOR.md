# EFFECTS BEHAVIOR - LAB RESCUE

Aktuální chování efektů podle firmwaru.

## Tabulka efektů

| Situace | Reactor orange | Reactor red | Warning strip | Beeper | Siréna | Kouř + fan | Vibrace | Popis |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| Boot / start systému | OFF | OFF | OFF | krátké pípnutí | OFF | OFF | OFF | Po startu se efekty vypnou, pak jen krátký zvuk podle I2C testu. |
| I2C test PASS | OFF | OFF | OFF | krátké pípnutí `120 ms` | OFF | OFF | OFF | Systém potvrdí, že vidí LCD + MCP. |
| I2C test FAIL | OFF | OFF | OFF | delší pípnutí `500 ms` | OFF | OFF | OFF | Chyba hardware, ale systém nespadne. |
| Start hry | bliká | OFF | OFF | krátké pípnutí `80 ms` | OFF | OFF | OFF | Hra začíná, reaktor “žije”. |
| Běžná hra, čas > 3 min | pomalu bliká | OFF | OFF | jen při události | OFF | OFF | OFF | Klidnější napětí, oranžový reaktor pulzuje. |
| Běžná hra, čas 1-3 min | rychleji bliká | OFF | OFF | jen při události | OFF | OFF | OFF | Blikání se zrychlí podle zbývajícího času. |
| Poslední minuta | rychle bliká | rychle bliká | rychle bliká | jen při události | OFF | OFF | pulzuje, pokud je vibrace ON | Kritický stav, hra má být nervóznější. |
| Hráč zlepší postup | dle hry | dle času | dle času | krátce `45 ms` | OFF | OFF | dle času | LCD ukáže `DOBRE!`, případně `SKORO!`. |
| Hráč zhorší stav | dle hry | dle času | dle času | delší pípnutí `160 ms` | OFF | OFF | dle času | LCD ukáže `ZKUS JINAK` nebo `SKORO!`. |
| Získání části kódu | dle hry | dle času | dle času | `180 ms` | OFF | OFF | dle času | Po dokončení puzzle se ukáže část kódu. |
| ARM stisknut | dle hry | dle času | dle času | `70 ms` | OFF | OFF | dle času | Spustí se 5s okno na STABILIZE. |
| ARM timeout | dle hry | dle času | dle času | `250 ms` | OFF | OFF | dle času | LCD ukáže `SKORO! / ZNOVU ARM`. |
| Zadávání číslice kódu | dle hry | dle času | dle času | `35 ms` | OFF | OFF | dle času | Každá číslice krátce pípne. |
| Mazání `*` | dle hry | dle času | dle času | `40 ms` | OFF | OFF | dle času | Mazání poslední číslice. |
| Špatný kód | dle hry | dle času | dle času | `300 ms` | OFF | OFF | dle času | LCD ukáže `SKORO! / KOD NESEDI`. |
| Výhra | ON trvale | OFF | OFF | vítězné delší pípnutí `450 ms` | OFF | OFF | OFF | Reaktor stabilní, nebezpečné efekty vypnuté. |
| Prohra / čas vyprší | OFF | bliká | bliká | alarm pípnutí `800 ms` | ON | ON, pokud je kouř povolený | bliká, pokud je vibrace povolená | Plný alarm: siréna, kouř, červené blikání, vibrace. |
| Návrat z WIN/FAIL do menu | OFF | OFF | OFF | OFF | OFF | OFF | OFF | `io.allOff()` vypne výstupy. |
| POWER MANUAL | ručně podle položky | ručně podle položky | ručně ON/OFF | ručně ON/OFF | ručně ON/OFF | ručně ON/OFF | ručně ON/OFF | Servisní ruční test, při odchodu vypne power výstupy. |

## Rychlost blikání

| Zbývající čas | Rychlost blikání |
|---|---:|
| více než 180 s | `700 ms` |
| 60-180 s | `350 ms` |
| méně než 60 s | `180 ms` |

## Nápady pro živější efekty

| Situace | Efekt navíc |
|---|---|
| Každý dokončený puzzle | krátká sekvence 2-3 pípnutí místo jednoho |
| Přepínače skoro hotové | krátké oranžové zablikání reaktoru |
| Chyba v kabelu/bludišti | krátký warning strip záblesk |
| Posledních 30 sekund | občasná krátká vibrace, ne trvale |
| Před finálním ARM | oranžový reaktor ON, warning strip pomalý pulz |
| Zadání správného kódu | rychlé zelené “rozsvícení” přes LED sekce |
| Zadání špatného kódu | warning strip 2x blikne + hlubší pípnutí |

## Poznámka

Aktuálně je systém efektů spíš bezpečný a konzervativní.
Siréna a kouř se spouští jen při `FAIL` nebo při ručním testu.
Po dokončení fyzického zapojení lze přidat dramatičtější krátké efekty během hry.

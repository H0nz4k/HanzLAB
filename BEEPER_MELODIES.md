# BEEPER MELODIES - LAB RESCUE

Status: approved for active beeper hardware in version `0.1.2`.

Poznamka: Aktualni panel pouziva aktivni beeper. Firmware proto pouziva rytmicke motivy ON/OFF. Skutecne melodie s vyskou tonu zustavaji jen jako moznost pro budouci pasivni piezo pripojene primo na GPIO.

Možnosti zvuků a melodií přes beeper.

## Důležité rozlišení

Existují dva běžné typy beeperu:

| Typ | Co umí | Jak se ovládá |
|---|---|---|
| Aktivní beeper | pípá sám jedním tónem | ON/OFF |
| Pasivní piezo | umí různé frekvence/tóny | PWM/tone |

V aktuálním zapojení je beeper přes:

```text
MCP #4 GPA4 -> ULN2803A -> beeper
```

To je výborné pro ON/OFF rytmy.
Není to ideální pro přesné melodie s výškou tónu, protože MCP23017 přes I2C není rychlý PWM výstup.

## Co jde s aktuálním aktivním beeperem

Jdou dělat rytmické melodie:

- krátké pípnutí,
- dvojpípnutí,
- potvrzovací rytmus,
- chybový rytmus,
- alarmový rytmus,
- vítězná fanfára z krátkých/dlouhých pípnutí.

Nejde dobře dělat:

- skutečné melodie s tóny C-D-E-F,
- plynulé změny frekvence,
- hudební znělky s výškou tónu.

## Doporučené rytmy pro aktuální hardware

### Click

Použití:
- pohyb v menu,
- zadání číslice.

```text
ON 30 ms
OFF
```

### OK

Použití:
- správný krok,
- zlepšení postupu.

```text
ON 45 ms
OFF 50 ms
ON 70 ms
OFF
```

### Skoro

Použití:
- chybí poslední krok,
- ARM timeout,
- špatný kód, ale nechceme tvrdý alarm.

```text
ON 80 ms
OFF 80 ms
ON 80 ms
OFF 80 ms
ON 160 ms
OFF
```

### Error

Použití:
- zhoršení stavu,
- špatný kabel,
- špatný kód.

```text
ON 180 ms
OFF 80 ms
ON 80 ms
OFF
```

### Puzzle complete

Použití:
- dokončené přepínače,
- dokončené bludiště,
- dokončené kabely.

```text
ON 60 ms
OFF 60 ms
ON 60 ms
OFF 60 ms
ON 180 ms
OFF
```

### Win

Použití:
- výhra.

```text
ON 80 ms
OFF 80 ms
ON 80 ms
OFF 80 ms
ON 160 ms
OFF 100 ms
ON 240 ms
OFF
```

### Fail alarm beeper

Použití:
- doplněk k siréně.

```text
ON 250 ms
OFF 150 ms
ON 250 ms
OFF 150 ms
opakovat
```

## Návrh implementace rytmů

Místo jednoduchého:

```cpp
pulseBeep(80);
```

vytvořit beeper pattern systém:

```cpp
struct BeepStep {
  uint16_t durationMs;
  bool on;
};
```

Příklad:

```cpp
const BeepStep BEEP_OK[] = {
  {45, true},
  {50, false},
  {70, true},
  {0, false}
};
```

Controller by v `tick()` postupně přehrával kroky bez `delay()`.

Výhoda:

- zvuk nebude blokovat hru,
- můžeme mít různé rytmy,
- jednoduché přidávání nových efektů.

## Pokud chceme skutečné melodie

Pro opravdové tóny by bylo lepší přidat pasivní piezo na přímo řízený pin ESP8266.

Možné zapojení:

```text
NodeMCU GPIO -> odpor / tranzistor -> pasivní piezo -> GND
```

Pak by šlo použít:

```cpp
tone(pin, frequency, duration);
```

nebo vlastní PWM.

Pro NodeMCU by bylo potřeba vybrat bezpečný volný pin.
Teď jsou důležité piny:

```text
D3 = SDA
D4 = SCL
```

Pozor na bootovací piny ESP8266, aby beeper neblokoval start.

## Hudební motivy pro pasivní piezo

Pokud se později přidá pasivní piezo:

### OK motiv

```text
C5 E5
```

### Puzzle complete

```text
C5 E5 G5
```

### Win

```text
C5 E5 G5 C6
```

### Error

```text
G4 C4
```

### Fail

```text
C4 C4 C4 pauza C4 C4 C4
```

## Doporučení

Pro současný panel:

1. Nechat aktivní beeper přes ULN.
2. Přidat neblokující rytmické patterny.
3. Rytmy použít pro menu, chyby, zlepšení, dokončení puzzle, win/fail.

Pro budoucí verzi:

1. Přidat samostatné pasivní piezo na volný GPIO.
2. Aktivní beeper nechat jako alarm/click.
3. Pasivní piezo použít na skutečné melodie.

## Priorita pro další firmware

1. Implementovat `BeeperPattern`.
2. Nahradit `pulseBeep(ms)` pojmenovanými zvuky:
   - `soundClick`
   - `soundOk`
   - `soundAlmost`
   - `soundError`
   - `soundPuzzleDone`
   - `soundWin`
   - `soundFail`
3. Zachovat `POWER MANUAL` pro ruční test beeperu.

## Stav ve firmware

Prvni verze rytmickych zvuku je uz ve firmware doplnena v:

```text
src/EffectsController.h
src/EffectsController.cpp
code.ino
```

Pridane patterny:

| Pattern | Pouziti |
|---|---|
| `BeepPattern::Click` | stisk klavesy, mazani, vypnuti v manual testu |
| `BeepPattern::Ok` | dobry krok, start hry, ARM stisk |
| `BeepPattern::Almost` | skoro hotovo, ARM timeout |
| `BeepPattern::Error` | horsi stav, spatny kod, chyba v testu klavesnice |
| `BeepPattern::PuzzleDone` | hotovy puzzle a zobrazeni casti kodu |
| `BeepPattern::Win` | vyhra |
| `BeepPattern::Fail` | prohra / selhani jadra |
| `BeepPattern::BootOk` | I2C test PASS |
| `BeepPattern::BootFail` | I2C test FAIL |

Zvuky jsou neblokujici: prehravaji se postupne v `effects.tick()`, takze nezastavuji menu ani hru.
Stara funkce `pulseBeep(ms)` zustava v kodu jako jednoducha zaloha pro rychle jednorazove pipnuti.

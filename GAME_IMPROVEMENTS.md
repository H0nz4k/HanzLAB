# GAME IMPROVEMENTS - LAB RESCUE

Status: approved for firmware/game direction in version `0.1.2`.

Poznamka: Tyto napady jsou brane jako cilovy smer pro dalsi oziveni hry. Ne vsechny body musi byt zapnute najednou; nejprve ma smysl nasadit zvuky, kratke LCD hlasky a male svetelne reakce na chyby/uspechy.

Nápady na zpestření, větší atmosféru a lepší herní tok.

## Cíl

Hra má působit jako živý laboratorní panel, ne jen jako sada testů.
Hráči by měli cítit:

- postupné zvyšování napětí,
- zpětnou vazbu po každém dobrém i špatném kroku,
- jasné fáze mise,
- finální dramatickou sekvenci.

## Herní rytmus

| Část hry | Co má hráč cítit | Doporučené efekty |
|---|---|---|
| Boot | Laboratoř se probouzí | krátké pípnutí, oranžový reaktor, LCD `Hanz LAB26` |
| Start hry | Poplach začal | `REAKTOR ALARM`, oranžové pulzování, krátké pípnutí |
| Přepínače | Obnovujeme energii | zelené LED za správné přepínače, červené uzly jako tlak |
| Bludiště | Stabilizace chladiva | LAB LED, `TOK CHLADIVA`, warning při chybě |
| Kabely | Přepojování toku | WIRE LED, krátké pípnutí při zlepšení |
| ARM | Napětí před finále | oranžový reaktor ON/pulz, LCD odpočet |
| Kód | Ticho před rozhodnutím | jemné pípnutí číslic, warning při chybě |
| Výhra | Úleva | zelené LED, vítězný rytmus, vypnout nebezpečné efekty |
| Prohra | Havárie | siréna, warning strip, reactor red, kouř, vibrace |

## Doporučené LCD hlášky

### Start

```text
REAKTOR ALARM
ZACHRAN LAB
```

```text
SYSTEM NESTAB.
CAS BEZI
```

### Přepínače

```text
OBNOV ENERGII
S1-S5 DO POZIC
```

```text
UZLY NESTAB.
HLEDEJ POZICE
```

```text
DOBRE!
DALSI UZEL
```

### Bludiště

```text
TOK CHLADIVA
NAJDI CESTU
```

```text
POZOR NA SMER
CHLADIVO KLESA
```

```text
SKORO!
TOK SE ZLEPSUJE
```

### Kabely

```text
PREPOJ TOKY
SLEDUJ LED
```

```text
KABELY NESTAB.
ZKUS JINAK
```

```text
SIGNAL OK
DALSI VETEV
```

### Finále

```text
FINALNI SEK.
STISKNI ARM
```

```text
ARM AKTIVNI
STISKNI STAB
```

```text
STABILIZACE
ZADEJ KOD
```

### Výhra

```text
REAKTOR OK
LAB ZACHRANEN
```

```text
USPECH
TYM PREZIL
```

### Prohra

```text
SELHANI JADRA
EVAKUACE
```

```text
REAKTOR FAIL
KOUR AKTIVNI
```

## Zpětná vazba podle postupu

| Událost | LCD | Zvuk | Světlo |
|---|---|---|---|
| První správný krok | `DOBRY START` | krátké pípnutí | zelená LED |
| Zlepšení o 1 bod | `DOBRE!` | krátké pípnutí | jemný blik |
| Chybí poslední bod | `SKORO!` | dvojité pípnutí | oranžový pulz |
| Zhoršení | `ZKUS JINAK` | hlubší/kratší alarm rytmus | warning strip blik |
| Puzzle dokončeno | `CAST KODU` | malá fanfára | zelená sekce |
| Špatný kód | `SKORO! KOD NESEDI` | chybový rytmus | warning 2x |
| ARM timeout | `SKORO! ZNOVU ARM` | chybový rytmus | reactor red blik |

## Efekty podle zbývajícího času

| Čas | Chování |
|---|---|
| 30+ minut / začátek | oranžový reaktor pomalu pulzuje |
| poslední 3 minuty | oranžové blikání zrychlí |
| poslední 60 sekund | red + warning strip bliká, občas vibrace |
| poslední 20 sekund | krátká vibrace každé 2-3 s, pokud je povolená |
| čas vypršel | FAIL: siréna, kouř, červený reaktor, warning strip |

## Návrh zábavnějších sekvencí

### Dokončení puzzle

```text
BEEP 60 ms
pauza 60 ms
BEEP 100 ms
```

LCD:

```text
SYSTEM OK
KOD CAST: XX
```

### Chyba

```text
BEEP 180 ms
pauza 80 ms
BEEP 80 ms
```

LCD:

```text
SKORO!
ZKUS JINAK
```

### Výhra

```text
krátké pípnutí
krátké pípnutí
delší pípnutí
delší pípnutí
```

LED:

- vypnout red/warning,
- zapnout start/goal,
- oranžový reaktor nechat jemně svítit nebo vypnout.

### Prohra

```text
siréna ON
warning blik
reactor red blik
kouř/fan ON
vibrace pulzuje
```

Po 20-30 sekundách by bylo dobré nabídnout návrat do menu, aby siréna nekřičela donekonečna.

## Nápady na rozšíření herní logiky

### 1. Chyby ubírají čas

| Obtížnost | Penalizace |
|---|---|
| EASY | jen pípnutí |
| MEDIUM | -15 s |
| HARD | -30 s nebo warning event |

### 2. Krátké náhodné hlášky

Každých 20-40 sekund během hry může LCD na chvíli ukázat jednu hlášku:

```text
TLAK STOUPA
JADRO KOLISA
CHLADIVO KLESA
SYSTEM CEKA
POZOR NA TOK
```

### 3. Stres event

Jednou za hru:

```text
NAPETI KOLISA
STISKNI STAB
```

Hráč musí do 5 s stisknout `STABILIZE`, jinak přijde penalizace.

### 4. Více částí finálního kódu

Každá fáze dá část kódu:

| Fáze | Výstup |
|---|---|
| Přepínače | první 2 číslice |
| Bludiště | druhé 2 číslice |
| Kabely nebo matematika | poslední 2 číslice |

### 5. Paměťový moment

Po dokončení fáze LCD ukáže kód jen 3-5 sekund.
Hráči si ho musí zapsat.

## Priorita implementace

1. Lepší zvukové rytmy přes beeper.
2. Krátký warning strip blik při chybě.
3. Fanfára při dokončení puzzle.
4. Penalizace časem podle obtížnosti.
5. Matematické úlohy generující část kódu.
6. Stres event `STABILIZE`.
7. Časově omezený FAIL alarm, pak menu.

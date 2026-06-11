# MATH TASKS DESIGN - LAB RESCUE

Status: approved for firmware/game direction in version `0.1.2`.

Poznamka: Matematicke ulohy jsou brane jako dalsi planovana herni vrstva. Doporučený prvni krok je pridat volitelny matematicky blok, ktery vygeneruje jednu nebo vice dvoucifernych casti finalniho kodu podle nastaveneho veku/obtiznosti.

Návrh matematických úloh pro režimy `8 LET`, `10 LET`, `12 LET`, `14 LET`.

## Cíl matematiky

Matematika nemá hráče zastavit na dlouho.
Má být krátká, tematická a má generovat část finálního kódu.

Doporučený model:

- ve hře jsou 3 matematické úlohy,
- každá úloha vrátí dvouciferné číslo,
- finální kód je spojení tří výsledků.

Příklad:

```text
Uloha 1 = 31
Uloha 2 = 57
Uloha 3 = 12
Finalni kod = 315712
```

Pokud výsledek není dvouciferný:

| Výsledek | Kódová část |
|---:|---:|
| 7 | `07` |
| 103 | `03` |
| -4 | `04` |
| 150 | `50` |

Pravidlo:

```text
codePart = abs(vysledek) % 100
```

Zobrazovat jako dvě číslice:

```text
0 -> 00
7 -> 07
42 -> 42
```

## LCD formát

LCD má 16×2, proto otázky musí být krátké.

### Jednoduchý příklad

```text
MAT 1/3
25 + 6 = ?
```

Po zadání:

```text
SPRAVNE
KOD CAST 31
```

Při chybě:

```text
SKORO!
ZKUS ZNOVU
```

### Laboratorní slovní úloha

Delší zadání je potřeba stránkovat:

```text
REAKTOR 200MW
-25 PROC
```

```text
NOVY VYKON?
ZADEJ CISLO
```

## Ovládání keypad

| Klávesa | Funkce |
|---|---|
| `0-9` | zadání čísla |
| `*` | smazat poslední číslici |
| `#` | potvrdit |

Pro záporné výsledky doporučuji nepoužívat znaménko v keypad režimu.
Firmware může počítat s absolutní hodnotou nebo modulo výsledkem.

## Kategorie 8 LET

Zaměření:

- sčítání a odčítání do 100,
- malá násobilka,
- jednoduché dělení.

### Připravené úlohy

| Zadání | Výsledek | Kódová část |
|---|---:|---:|
| `25 + 6` | 31 | 31 |
| `42 - 5` | 37 | 37 |
| `60 + 24` | 84 | 84 |
| `70 - 13` | 57 | 57 |
| `34 + 17` | 51 | 51 |
| `81 - 29` | 52 | 52 |
| `56 + 28` | 84 | 84 |
| `92 - 47` | 45 | 45 |
| `6 x 7` | 42 | 42 |
| `8 x 5` | 40 | 40 |
| `9 x 4` | 36 | 36 |
| `7 x 8` | 56 | 56 |
| `36 : 6` | 6 | 06 |
| `42 : 7` | 6 | 06 |
| `54 : 9` | 6 | 06 |
| `63 : 7` | 9 | 09 |

### Tematické varianty

| Zadání | Výsledek |
|---|---:|
| `V laboratori je 25 modulu. Pridano 6. Kolik celkem?` | 31 |
| `V nadrzi bylo 70 l. Uteklo 13 l. Kolik zustalo?` | 57 |
| `6 polic ma 7 vzorku. Kolik vzorku?` | 42 |

## Kategorie 10 LET

Zaměření:

- násobení desítek,
- dělení větších čísel,
- jednoduché smíšené příklady.

### Připravené úlohy

| Zadání | Výsledek | Kódová část |
|---|---:|---:|
| `40 x 6` | 240 | 40 |
| `80 x 2` | 160 | 60 |
| `70 x 8` | 560 | 60 |
| `90 x 4` | 360 | 60 |
| `240 : 4` | 60 | 60 |
| `420 : 7` | 60 | 60 |
| `360 : 6` | 60 | 60 |
| `560 : 8` | 70 | 70 |
| `12 x 8` | 96 | 96 |
| `15 x 6` | 90 | 90 |
| `96 : 4` | 24 | 24 |
| `84 : 7` | 12 | 12 |

### Tematické varianty

| Zadání | Výsledek |
|---|---:|
| `40 senzoru ma 6 kontaktu. Kolik kontaktu?` | 240 |
| `420 jednotek energie rozdel na 7 vetvi.` | 60 |
| `12 panelu po 8 LED. Kolik LED?` | 96 |

## Kategorie 12 LET

Zaměření:

- desetinná čísla,
- záporná čísla,
- procenta,
- jednoduché zlomky.

Kvůli keypad bez desetinné čárky doporučuji zadávat výsledky převedené na celé číslo, nebo používat úlohy s celým výsledkem.

### Připravené úlohy

| Zadání | Výsledek | Kódová část |
|---|---:|---:|
| `1.5 + 2.7` | 4.2 | 42 |
| `3.2 + 4.8` | 8.0 | 80 |
| `0.4 x 6` | 2.4 | 24 |
| `1.2 : 3` | 0.4 | 04 |
| `5 - 7` | -2 | 02 |
| `3 - 12` | -9 | 09 |
| `-4 + 9` | 5 | 05 |
| `-8 + 3` | -5 | 05 |
| `10 % z 80` | 8 | 08 |
| `25 % ze 40` | 10 | 10 |
| `50 % ze 120` | 60 | 60 |
| `20 % z 90` | 18 | 18 |
| `1/2 z 20` | 10 | 10 |
| `1/4 ze 100` | 25 | 25 |
| `3/4 z 40` | 30 | 30 |

### Pravidlo pro desetinné výsledky

Pro zadání na keypad:

```text
1.5 + 2.7 = 4.2
hráč zadá 42
```

Tedy výsledek krát 10, pokud má jedno desetinné místo.

## Kategorie 14 LET

Zaměření:

- laboratorní slovní úlohy,
- procenta,
- výkon reaktoru,
- chladivo,
- baterie,
- energie.

### Připravené úlohy

| Zadání | Výsledek | Kódová část |
|---|---:|---:|
| `Reaktor 200 MW, snizeni o 25 %. Novy vykon?` | 150 | 50 |
| `120 l chladiva, uniklo 15 %. Kolik zustalo?` | 102 | 02 |
| `Baterie 500 Ah, spotreba 38 %. Kolik zbyva?` | 310 | 10 |
| `Reaktor 180 MW, navyseni o 10 %. Novy vykon?` | 198 | 98 |
| `Chladivo 240 l, zbyva 75 %. Kolik litru?` | 180 | 80 |
| `Generator 320 kW, pokles 30 %. Novy vykon?` | 224 | 24 |
| `Nadrz 150 l, doplneno 20 %. Kolik celkem?` | 180 | 80 |
| `Akumulator 600 Ah, zbyva 45 %. Kolik Ah?` | 270 | 70 |

### Kratší LCD verze

```text
REAKTOR 200MW
-25 PROC
```

```text
NOVY VYKON?
```

Výsledek:

```text
150
```

Kódová část:

```text
50
```

## Doporučené zapojení do hry

### EASY

- matematika vypnuto nebo `8 LET`,
- pokud zapnuto, použít 1 úlohu,
- výsledek dá poslední 2 číslice kódu.

### MEDIUM

- `10 LET` nebo `12 LET`,
- použít 2 úlohy,
- každá dá 2 číslice kódu.

### HARD

- `12 LET` nebo `14 LET`,
- použít 3 úlohy,
- celý finální kód vzniká z matematiky.

## Implementační návrh

Datová struktura:

```cpp
struct MathTask {
  const char* line1;
  const char* line2;
  int answer;
  uint8_t scale; // 1 = cele cislo, 10 = jedno desetinne misto bez carky
};
```

Vyhodnocení:

```cpp
expectedInput = abs(answer) % 100;
```

Pro desetinné výsledky:

```cpp
display: 1.5 + 2.7
answer: 42
scale: 10
```

## Poznámky

- Úlohy musí být krátké, aby se vešly na 16×2 LCD.
- Slovní úlohy je lepší stránkovat po dvou obrazovkách.
- Matematika by neměla zablokovat celou hru moc dlouho.
- Při chybě dát 1-2 opakování podle obtížnosti.

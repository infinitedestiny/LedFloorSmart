# 6. Diario delle misure

## Lampada originale

| Misura | Esito |
|---|---|
| Pezzo nero superiore | Ø 17,7 mm, 56,6 mm + 8 mm di tappino, fessura 9,9 mm |
| LED RGB, dall'alto | 23 + 25 + 24 = 72 |
| `DO` a lampada spenta | circa 0,6 V |
| Bianco massimo | 1600 lux a circa 200 mm, con foglio |

## Prova RGB (24/12/2026): riuscita

U1 ancora montato, lampada sulla sua USB, ESP32 alimentato a parte. Collegati solo massa e `DO` → GPIO4, senza resistenza.

Durante la prova Windows ha segnalato "sovratensione sulla porta USB". La lampada era alimentata dal PC con bianco e RGB accesi: causa quasi certa, troppa corrente per la porta.

## Dopo la rimozione di U1

| Punto | Lettura |
|---|---|
| U1.2 | 3,3 V |
| U1.3 | 3,3 V |
| U1.6 | 3,3 V; 6 MΩ verso U1.2 a lampada spenta |
| U1.1 a riposo | 0,1 V |
| U1.1 al tocco | impulso, letto dal tester come circa 1–1,8 V; torna subito a riposo |

## Correzioni

- R9 vale 1 kΩ, non 200 Ω: la sigla "102" era stata letta capovolta.
- Le prime letture in lux erano sbagliate e sono state sostituite.

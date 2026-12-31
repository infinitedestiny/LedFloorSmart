# 6. Diario delle misure

## Lampada originale

| Misura | Esito |
|---|---|
| Pezzo nero superiore | Ø 17,7 mm, 56,6 mm + 8 mm di tappino, fessura 9,9 mm |
| LED RGB, dall'alto | 23 + 25 + 24 = 72 |
| `DO` a lampada spenta | circa 0,6 V |
| Bianco massimo | 1600 lux a circa 200 mm, con foglio: **lettura dubbia**, non usarla come limite |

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

## Ricevitori IR

Continuità a lampada scollegata. Gamba di uscita: sul retro quella lato `DO`, sul lato LED quella opposta a `DO`.

| Tra | E | Esito |
|---|---|---|
| U1.4 | gamba centrale di entrambi i ricevitori | suona |
| U1.3 | gamba di uscita di entrambi i ricevitori | suona |
| uscita del ricevitore sul retro | uscita del ricevitore lato LED | suona |
| U1.3 | U1.6 | non suona |
| U1.6 | tutte le gambe di entrambi i ricevitori | non suona |
| C8, un capo | massa e gamba centrale di entrambi i ricevitori | suona |
| C8, altro capo (+) | gamba + di entrambi i ricevitori | suona |
| C8, capo + | U1.2 | nessun collegamento |
| C8, capo + | `VIN` | 10 MΩ, nessun collegamento diretto |

A scheda alimentata: 3,3 V sul capo + di C8 e 3,3 V su U1.3 a riposo. Il percorso che porta i 3,3 V ai ricevitori non è stato trovato, ma non serve aggiungere fili. La risposta al telecomando è stata poi confermata il 26/12/2026.

## Prove con WLED sul banco (24/12/2026)

| Funzione | Esito |
|---|---|
| Bianco caldo, GPIO3 | si accende; all'inizio sembrava guasto, mancava la scelta dell'effetto sul segmento |
| Touch, GPIO1 | funziona sul banco; **non risponde attraverso la plastica del tappino** (30/12/2026). Rimandato, si usa Home Assistant |
| Segmenti | spariscono al riavvio: vanno salvati in un preset caricato all'avvio |
| Telecomando, GPIO0 | ricevitori funzionanti: 21 tasti, 21 codici diversi letti il 26/12/2026 |

Telecomando: 21 tasti, pila CR2025, etichetta "IAN 523763_2601", "14181605L-TR", Briloner Leuchten.

## Configurazione definitiva (26/12/2026)

Applicate le impostazioni della [guida](04-wled.md) e caricati `presets.json` e `ir.json`: tutto funziona.

## Prova della clip (24/12/2026)

Prima stampa: presa sul tubo abbastanza buona, da rinforzare con un punto di colla. Coperchio un po' lento, accettabile. Quote del modello lasciate invariate.

## Montaggio e collaudo (30/12/2026): riusciti

Foro nel pezzo nero e clip stampata: lampada montata, collaudata e in uso, comandata da Home Assistant. Unica funzione esclusa: il touch attraverso la plastica.

## Configurazione riletta dalla lampada (31/12/2026)

| Voce | Valore |
|---|---|
| WLED | 16.1.0; calcolo del PWM del bianco invariato rispetto alla 16.0.1 |
| Global brightness factor | 50%, scelto dopo le prove |
| Limitatore RGB | 1200 mA |
| PWM del bianco | 4882 Hz (*Slowest*) |
| Avvio | spenta, preset 1, luminosità 128 |
| Wi-Fi a lampada montata | −64 dBm, segnale 72% |
| Tempo dall'ultimo riavvio | quasi 40 ore |
| Preset aggiunti | 3 "Bianco pieno", 4 "Flusso viola" |

GPIO, segmenti, pulsante e `ir.json` corrispondono alla [guida](04-wled.md). La corrente resta non misurata.

## Correzioni

- Per il touch era stata indicata una resistenza da 10 kΩ tra le piazzole 1 e 2: non va montata, spinge il segnale verso 3,3 V.
- U1.6 non è il ricevitore IR lato LED: i due ricevitori sono uniti su U1.3. GPIO0 va quindi sulla piazzola 3.
- R9 vale 1 kΩ, non 200 Ω: la sigla "102" era stata letta capovolta.
- Le letture in lux non sono coerenti tra loro (80–250 e poi 1600 con lo stesso foglio): il limite del bianco si basa ora sulla corrente.

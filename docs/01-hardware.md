# 1. Com'è fatta la lampada

Livarno (LIDL), altezza 124 cm, alimentazione USB 5 V, dichiarata 9 W e 900 lm. Tre strip rigide in serie, con la scheda di controllo in cima.

```
Base USB ──(+ / −)──> strip 3 ══ strip 2 ══ strip 1 + scheda di controllo
                      (basso)               (alto)
+5V e massa salgono  ─────────────────────────────>
<───────────────  dati RGB e ritorno del bianco scendono dall'alto
```

Tra le strip ci sono 4 contatti: +5 V, massa, dati, bianco (`M`). Il loro ordine fisico non è stato verificato. La base usa solo + e −.

## LED

| Strip | LED RGB | Indici in WLED |
|---|---|---|
| 1 (in alto) | 23 | 0–22 |
| 2 (centrale) | 25 | 23–47 |
| 3 (in basso) | 24 | 48–71 |
| **Totale** | **72** | 0–71 |

- **RGB:** 5050 indirizzabili, comandati da WLED come WS281x con ordine GRB.
- **Bianco caldo:** LED separati, ognuno con una resistenza da 10 Ω, tutti in parallelo. Sono un canale unico, non indirizzabile.

## Scheda di controllo

![Scheda annotata](../immagini/piedinatura-scheda.jpg)

| Sigla | Cos'è |
|---|---|
| U1 | microcontrollore originale (SOP-8 senza sigla): **rimosso** |
| Q1 | MOSFET "A09T", accende il bianco caldo |
| R9, R3 | 1 kΩ in serie al gate di Q1; 10 kΩ che lo tiene spento |
| R2 | 1 kΩ in serie ai dati, tra U1.5 e `DO` |
| U4 | regolatore a 3,3 V, siglato "662K" |
| U6 | chip touch, disposizione come un TTP223 |
| U5, Q2 | microfono e amplificatore, non riutilizzati |
| — | due ricevitori IR, uno sul lato LED e uno sul retro, con le uscite unite su U1.3; già alimentati a 3,3 V dalla scheda |

### Piazzole di U1

Con il ricevitore IR in alto, il pin 1 è in alto a destra, accanto al pallino. Fila in alto da destra: 1-2-3-4. Fila in basso da sinistra: 5-6-7-8.

| Pin | Funzione | Verifica |
|---|---|---|
| 1 | uscita touch | 0,1 V a riposo, breve impulso alto al tocco; [non risponde attraverso la plastica](04-wled.md#touch) |
| 2 | alimentazione | 3,3 V |
| 3 | uscita di entrambi i ricevitori IR | continuità con la gamba di uscita di tutti e due; 3,3 V a riposo |
| 4 | massa | continuità con `−` |
| 5 | dati RGB | 1 kΩ verso `DO` |
| 6 | sconosciuta, non collegare | 3,3 V a riposo; 6 MΩ verso il pin 2; nessuna continuità con i ricevitori IR né con il pin 3 |
| 7 | PWM bianco caldo | 1 kΩ verso il gate di Q1 |
| 8 | audio del microfono | solo dedotto dalle piste |

## Microfono

È analogico, e su ESP32-C3 WLED accetta solo microfoni digitali I2S. Per gli effetti musicali serve un INMP441, che occupa altri 3 GPIO.

**Scelta attuale: nessun microfono.** Per aggiungerlo in futuro bisogna modificare la clip, che non ha il vano per contenerlo.

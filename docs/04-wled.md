# 4. Configurazione WLED

Versione di riferimento: 16.0.1, installata da [install.wled.me](https://install.wled.me) con Chrome o Edge.

## LED Preferences

Imposta **per prima cosa** *Global brightness factor* a **30%** (vedi [taratura](05-taratura-e-collaudo.md)).

| | Uscita 1 | Uscita 2 |
|---|---|---|
| Tipo | WS281x | PWM White |
| GPIO | 4 | 3 |
| Inizio | 0 | 72 |
| Lunghezza | 72 | 1 |
| Ordine colori | GRB | — |
| Limite di corrente | 1000 mA | non disponibile |

## Segmenti

| Nome | Inizio | Fine |
|---|---|---|
| RGB | 0 | 72 |
| Bianco caldo | 72 | 73 |

Il numero finale è escluso. Il LED 0 è in alto: per effetti che salgono dal basso, attivare *Reverse direction* sul segmento RGB.

## Touch

Pulsante su GPIO **1**, tipo **Pushbutton inverted**. Se un pulsante è assegnato a GPIO 0 va tolto, perché serve per l'IR.

Il touch dà un impulso breve, e WLED scarta quelli sotto i 50 ms. Se i tocchi non vengono riconosciuti:

1. crea un preset (per esempio il 10) con questo comando API:
   ```json
   {"on":"t"}
   ```
2. in *Time & Macros* assegna **lo stesso preset** a pressione breve, lunga e doppia. In questo caso WLED reagisce subito, senza attendere i 50 ms.

## Telecomando IR

GPIO **0**, tipo **JSON remote**. I codici si leggono dalla porta seriale: da install.wled.me, *Logs & Console*, premendo un tasto compare `IR recv: 0x…`.

| Tasto | Codice |
|---|---|
| da rilevare | |

`0xFFFFFFFF` indica solo la ripetizione. Con i codici si compila il file `ir.json`, da caricare nell'ESP32 dalla pagina `/edit`.

## Home Assistant

L'integrazione WLED di solito rileva la lampada da sola quando è sulla stessa rete. RGB e bianco caldo compaiono come segmenti separati.

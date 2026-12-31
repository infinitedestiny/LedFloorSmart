# 4. Configurazione WLED

Versione sulla lampada: **16.1.0**. La prima installazione era la 16.0.1, fatta da [install.wled.me](https://install.wled.me) con Chrome o Edge. Le voci qui sotto sono state scritte sulla 16.0.1. Valori riletti dalla lampada montata il 31/12/2026.

Il file [wled/presets.json](../wled/presets.json) contiene i preset pronti. Provato sulla lampada il 26/12/2026; i preset 3 e 4 sono stati aggiunti dopo, copiati dalla lampada.

## Ordine consigliato

1. *Security & Updates* → **Backup presets** e **Backup configuration**.
2. *LED Preferences* come sotto, poi **Save**.
3. *Security & Updates* → **Restore presets** con `wled/presets.json`. **Sostituisce tutti i preset esistenti.**
4. *Time & Macros*: assegnare il preset 10 al touch (serve anche se il touch non si usa, vedi [sotto](#touch)).
5. Togliere e ridare corrente, poi fare le [verifiche](#verifiche).

## LED Preferences

### LED setup

| Voce | Valore | Perché |
|---|---|---|
| Global brightness factor | **50%** sulla lampada; per iniziare **30%**, vedi [taratura](05-taratura-e-collaudo.md) | unico limite che agisce sul bianco |
| Enable automatic brightness limiter | sì | protegge l'alimentazione, solo per gli RGB |
| Maximum PSU Current | **1200 mA** | sotto gli 1,8 A dichiarati; vale solo per gli RGB |
| Use per-output limiter | no | c'è una sola uscita digitale |
| Make a segment for each output | sì | crea da solo i segmenti RGB e bianco |

| | Uscita 1 | Uscita 2 |
|---|---|---|
| Tipo | WS281x | PWM White |
| GPIO | 4 | 3 |
| Inizio | 0 | 72 |
| Lunghezza | 72 | 1 |
| Ordine colori | GRB | — |
| Auto-calculate W channel | — | **None** |
| Clock | — | **Slowest** |

- **None** fa comparire il cursore del bianco nel segmento. *Global override for Auto-calculate white* deve restare *Disabled*.
- **Slowest** è la frequenza PWM più bassa. Il MOSFET è pilotato attraverso 1 kΩ e commuta lentamente: con meno commutazioni dovrebbe scaldare meno e regolare meglio alle luci basse. È una stima, da confermare a occhio: se si nota sfarfallio, tornare a *Normal*.

### Color & White

*Use Gamma correction for color*: sì. *for brightness*: no.

### Hardware setup

| Voce | Valore |
|---|---|
| Pulsante 0 | GPIO **1**, **Pushbutton inverted** |
| Altri pulsanti | nessuno, soprattutto su GPIO 0 |
| Disable internal pull-up/down | no |
| Touch threshold | 32, non ha effetto sul C3 |
| IR GPIO | **0**, **JSON remote** |
| Relay GPIO | nessuno |

### General settings

| Voce | Valore | Perché |
|---|---|---|
| Turn LEDs on after power up/reset | **no** | dopo un blackout la lampada resta spenta |
| Bootup brightness | 128 | luminosità alla prima accensione |
| Apply preset at boot | **1** | ricrea i segmenti, che WLED non conserva da solo |

Se la lampada è comandata da una presa intelligente e deve accendersi quando arriva corrente, impostare il preset **2** all'avvio e *Turn LEDs on* a sì.

## Segmenti

| ID | Nome | Inizio | Fine |
|---|---|---|---|
| 0 | RGB | 0 | 72 |
| 1 | Bianco caldo | 72 | 73 |

Il numero finale è escluso. Il LED 0 è in alto: per effetti che salgono dal basso serve *Reverse direction* sul segmento RGB.

## Preset

| ID | Nome | Cosa fa |
|---|---|---|
| 1 | Avvio | prepara i segmenti e il bianco, **senza accendere** |
| 2 | Bianco caldo | solo bianco |
| 3 | Bianco pieno | solo bianco, **luminosità al massimo** |
| 4 | Flusso viola | Flow, blu-viola-magenta, **luminosità al massimo** |
| 10 | Touch | accende o spegne |
| 11–18 | Rosso, Verde, Blu, Arancio, Verde chiaro, Azzurro, Giallo, Viola | colore fisso, bianco spento |
| 20 | Cambio colore | Colorloop |
| 21 | Sfumature | Blends |
| 22 | Arcobaleno | Rainbow |
| 23 | Aurora | Aurora |
| 24 | Fuoco | Fire 2012, dal basso verso l'alto |
| 25 | Onde | Colorwaves |

Tranne il 3 e il 4, i preset non cambiano la luminosità scelta. Dopo il 3 o il 4 la barra resta al massimo anche per i preset successivi. **Nessuno accende bianco e RGB insieme**, così l'assorbimento resta più basso.

Per modificarne uno: cambiare la lampada, poi risalvarlo **con lo stesso ID** e *Save segment bounds* spuntata. Nei preset 1 e 10 non va salvato lo stato corrente, altrimenti smettono di fare il loro lavoro.

## Touch

> **Stato: non in uso.** Sul banco il segnale arriva a WLED, ma attraverso la plastica del tappino il touch non risponde. La causa non è stata cercata: la lampada si comanda da Home Assistant e il touch verrà rivisto più avanti. Primo controllo da fare: se il disco di rame aderisce bene all'interno del tappino.
>
> Finché il filo su GPIO 1 resta collegato e il pulsante configurato, lasciare assegnato il preset 10: evita il ripristino accidentale descritto qui sotto.

In *Time & Macros*, *Button Action Presets*: preset **10** per pressione **breve, lunga e doppia**, tutte e tre uguali. Serve per due motivi:

- WLED reagisce subito, mentre di norma scarta gli impulsi sotto i 50 ms;
- **evita un ripristino accidentale:** sul pulsante 0 senza preset, un segnale alto per oltre 5 secondi apre l'access point e oltre 10 secondi **cancella tutta la configurazione**.

Il touch va configurato come **primo pulsante** (0): il secondo, senza preset, cambia effetto invece di accendere.

## Telecomando IR

![Telecomando](../immagini/17-telecomando.jpg)

**File pronto: [ir.json](../wled/ir.json).** Si carica da *LED Preferences*, voce *JSON file*, dopo aver ripristinato [presets.json](../wled/presets.json), perché quasi tutti i tasti richiamano i preset.

Codici letti il 26/12/2026 dalla porta seriale, dove a ogni tasto compare `IR recv: 0x…`. `0xFFFFFFFF` indica solo la ripetizione.

| N. | Tasto | Comando | Codice |
|---|---|---|---|
| 1 | ON | `{"on":true}` | `0xFFA25D` |
| 2 | OFF | `{"on":false}` | `0xFF629D` |
| 3 | timer | dissolvenza in 30 minuti: `{"nl":{"on":true,"dur":30,"mode":1,"tbri":0}}` | `0xFFE21D` |
| 4 | R | preset 11 | `0xFF22DD` |
| 5 | G | preset 12 | `0xFF02FD` |
| 6 | B | preset 13 | `0xFFC23D` |
| 7 | rosso-arancio | preset 14 | `0xFFE01F` |
| 8 | verde chiaro | preset 15 | `0xFFA857` |
| 9 | azzurro | preset 16 | `0xFF906F` |
| 10 | giallo | preset 17 | `0xFF6897` |
| 11 | W | preset 2 | `0xFF9867` |
| 12 | viola | preset 18 | `0xFFB04F` |
| 13 | freccia su | `!incBri` | `0xFF30CF` |
| 14 | nota musicale | effetto successivo: `{"ps":"20~25~"}` | `0xFF18E7` |
| 15 | freccia giù | `!decBri` | `0xFF7A85` |
| 16 | ruota a spicchi | preset 20 | `0xFF10EF` |
| 17 | sfumatura scura | preset 21 | `0xFF38C7` |
| 18 | sfumatura vivace | preset 22 | `0xFF5AA5` |
| 19 | arcobaleno con frecce | preset 23 | `0xFF42BD` |
| 20 | anello colorato | preset 24 | `0xFF4AB5` |
| 21 | arcobaleno, ultimo tasto | preset 25 | `0xFF52AD` |

I tasti richiamano i preset: per cambiare colore o effetto basta modificare il preset, senza toccare `ir.json`.

## Wi-Fi e rete

| Voce | Valore |
|---|---|
| mDNS address | un nome facile, per esempio `lampada` → `http://lampada.local` |
| AP password | **cambiarla**: quella predefinita è pubblica |
| AP opens | *No connection after boot* |
| Disable WiFi sleep | sì, risposta più pronta |
| Max. TX power | lasciare il valore attuale; se il Wi-Fi è instabile, su questa scheda provare 8,5 dBm |

Dal router è utile assegnare alla lampada un **IP fisso**.

In *Time & Macros*: *Get time from NTP server* e fuso **CET/CEST**, se si vogliono accensioni a orario.

In *Security & Updates*, a lavoro finito: *Lock wireless (OTA) software update* con una propria password.

## Home Assistant

L'integrazione WLED di solito rileva la lampada da sola sulla stessa rete. RGB e bianco caldo compaiono come luci separate, una per segmento, e i preset come elenco selezionabile. Per la luce di tutti i giorni conviene richiamare i preset, che spengono da soli l'altro segmento.

## Verifiche

- [ ] dopo aver tolto e ridato corrente: lampada **spenta**, due segmenti con i loro nomi
- [ ] se si usa il touch, un tocco: si accende il bianco caldo; un altro: si spegne
- [ ] preset 11: si accendono gli RGB e il bianco si spegne
- [ ] preset 2: succede il contrario
- [ ] preset 24: il fuoco sale dal basso
- [ ] bianco al minimo e al massimo: nessuno sfarfallio

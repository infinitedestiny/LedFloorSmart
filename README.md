# LedFloorSmart

Conversione a [WLED](https://kno.wled.ge/) della lampada da terra Livarno (LIDL) con 72 LED RGB indirizzabili e bianco caldo. Un ESP32-C3 SuperMini sostituisce il microcontrollore originale e riusa MOSFET e ricevitori IR della scheda. Il touch è collegato ma **per ora non in uso**: attraverso la plastica del tappino non risponde.

## La lampada

È la "LED Floor Lamp" Livarno venduta da LIDL: 124 cm, alimentazione USB 5 V, 9 W e 900 lm dichiarati, con telecomando e tasto touch in cima.

<p align="center">
  <img src="immagini/readme/confezione.jpg" height="300" alt="Scatola della lampada Livarno LED Floor Lamp">
  <img src="immagini/readme/telecomando.jpg" height="300" alt="Telecomando originale a 21 tasti">
  <img src="immagini/readme/base.jpg" height="300" alt="Base tonda con cavo USB">
</p>

Smontata: profili neri, diffusori bianchi, una delle tre strip LED, il pezzo superiore con il tappino touch e, a sinistra, l'ESP32-C3.

<p align="center">
  <img src="immagini/readme/pezzi.jpg" width="800" alt="Pezzi della lampada smontata sul tavolo">
</p>

Dentro: la strip con LED RGB e bianchi alternati, la scheda originale senza il suo microcontrollore e l'ESP32-C3 che lo sostituisce.

<p align="center">
  <img src="immagini/readme/strip.jpg" height="300" alt="Strip LED con il disco touch">
  <img src="immagini/readme/scheda.jpg" height="300" alt="Scheda originale dopo la rimozione di U1">
  <img src="immagini/readme/esp32.jpg" height="300" alt="ESP32-C3 SuperMini">
</p>

Tutte le foto, a dimensione intera, sono in [immagini](immagini/).

## Collegamenti

![Schema dei collegamenti](immagini/schema-collegamenti.png)

## Guide

1. [Com'è fatta la lampada](docs/01-hardware.md)
2. [Cablaggio](docs/02-cablaggio.md)
3. [Stampa e montaggio](docs/03-stampa-e-montaggio.md)
4. [Configurazione WLED](docs/04-wled.md)
5. [Taratura e collaudo](docs/05-taratura-e-collaudo.md)
6. [Diario delle misure](docs/06-diario.md)

Altro: [preset WLED](wled/presets.json) · [telecomando](wled/ir.json) · [file di stampa 3D](stampa3d/) · [foto](immagini/)

## Stato

- [x] analisi della scheda e verifica col tester
- [x] microcontrollore originale rimosso, fili saldati
- [x] RGB e bianco caldo comandati da WLED
- [ ] touch: il segnale arriva a WLED sul banco, ma non funziona attraverso la plastica. **Rimandato**: la lampada si comanda da Home Assistant
- [x] ricevitori IR individuati: tutti e due sulla piazzola 3
- [x] configurazione WLED applicata, [preset](wled/presets.json) caricati
- [x] telecomando originale funzionante con [ir.json](wled/ir.json)
- [x] clip stampata e provata sul tubo: va bene, con un punto di colla
- [ ] montaggio
- [ ] taratura e collaudo

## Cosa manca, in ordine

1. **Montaggio:** foro da 5 mm, fili accorciati, condensatore da 470 µF, chiusura. Vedi [guida](docs/03-stampa-e-montaggio.md).
2. **Taratura del bianco** con le tre strip montate: fattore al 40% al massimo, oltre solo misurando la corrente. Vedi [guida](docs/05-taratura-e-collaudo.md).
3. **Collaudo:** un'ora al massimo controllando le temperature, Wi-Fi a lampada chiusa, telecomando dal divano.
4. **Finitura:** punto di colla sulla clip, blocco degli aggiornamenti con password, backup della configurazione.
5. **Più avanti, touch:** capire perché non risponde attraverso il tappino. Vedi [guida](docs/04-wled.md#touch).

## Avvertenze

- Alimentare solo a **5 V**, da un caricatore e non dalla porta del PC.
- Non collegare insieme la USB del PC all'ESP32 e la USB della lampada.
- Il bianco caldo **non** è protetto dal limitatore di WLED: impostare il *Global brightness factor* prima di accenderlo.

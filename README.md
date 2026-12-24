# LedFloorSmart

Conversione a [WLED](https://kno.wled.ge/) della lampada da terra Livarno (LIDL) con 72 LED RGB indirizzabili e bianco caldo. Un ESP32-C3 SuperMini sostituisce il microcontrollore originale e riusa MOSFET, touch e ricevitore IR della scheda.

![Schema dei collegamenti](immagini/schema-collegamenti.png)

## Guide

1. [Com'è fatta la lampada](docs/01-hardware.md)
2. [Cablaggio](docs/02-cablaggio.md)
3. [Stampa e montaggio](docs/03-stampa-e-montaggio.md)
4. [Configurazione WLED](docs/04-wled.md)
5. [Taratura e collaudo](docs/05-taratura-e-collaudo.md)
6. [Diario delle misure](docs/06-diario.md)

Altro: [file di stampa 3D](stampa3d/) · [foto](immagini/)

## Stato

- [x] analisi della scheda e verifica col tester
- [x] RGB comandati da WLED
- [x] microcontrollore originale rimosso
- [ ] prova del bianco caldo su GPIO3
- [ ] prova del touch su GPIO1
- [ ] codici del telecomando e file `ir.json`
- [ ] clip stampata e provata sul tubo
- [ ] foro, montaggio definitivo e taratura del bianco

## Avvertenze

- Alimentare solo a **5 V**, da un caricatore e non dalla porta del PC.
- Non collegare insieme la USB del PC all'ESP32 e la USB della lampada.
- Il bianco caldo **non** è protetto dal limitatore di WLED: impostare il *Global brightness factor* prima di accenderlo.

# LedFloorSmart

Conversione a [WLED](https://kno.wled.ge/) della lampada da terra Livarno (LIDL) con 72 LED RGB indirizzabili e bianco caldo. Un ESP32-C3 SuperMini sostituisce il microcontrollore originale e riusa MOSFET, touch e ricevitori IR della scheda.

![Schema dei collegamenti](immagini/schema-collegamenti.png)

## Guide

1. [Com'è fatta la lampada](docs/01-hardware.md)
2. [Cablaggio](docs/02-cablaggio.md)
3. [Stampa e montaggio](docs/03-stampa-e-montaggio.md)
4. [Configurazione WLED](docs/04-wled.md)
5. [Taratura e collaudo](docs/05-taratura-e-collaudo.md)
6. [Diario delle misure](docs/06-diario.md)

Altro: [preset WLED](wled/presets.json) · [file di stampa 3D](stampa3d/) · [foto](immagini/)

## Stato

- [x] analisi della scheda e verifica col tester
- [x] microcontrollore originale rimosso, fili saldati
- [x] RGB, bianco caldo e touch comandati da WLED, sul banco
- [x] ricevitori IR individuati: tutti e due sulla piazzola 3
- [ ] codici del telecomando
- [ ] configurazione WLED definitiva
- [ ] clip stampata e montaggio
- [ ] taratura e collaudo

## Cosa manca, in ordine

1. **WLED:** applicare la [configurazione](docs/04-wled.md) e caricare [presets.json](wled/presets.json), poi fare le verifiche in fondo alla guida.
2. **Telecomando:** leggere i 21 codici con l'ESP32 collegato al PC, creare `ir.json` e provarlo.
3. **Microfono, da decidere prima della stampa definitiva:** per gli effetti musicali serve un INMP441, e la clip attuale non ha il vano per contenerlo.
4. **Clip:** stamparla e provarla sul tubo, correggendo le quote se serve.
5. **Montaggio:** foro da 5 mm, fili accorciati, condensatore da 470 µF, chiusura. Vedi [guida](docs/03-stampa-e-montaggio.md).
6. **Taratura del bianco** con le tre strip montate: circa 1350 lux, mai oltre 1600.
7. **Collaudo:** un'ora al massimo controllando le temperature, Wi-Fi a lampada chiusa, telecomando dal divano.
8. **Finitura:** Home Assistant, blocco degli aggiornamenti con password, backup della configurazione.

## Avvertenze

- Alimentare solo a **5 V**, da un caricatore e non dalla porta del PC.
- Non collegare insieme la USB del PC all'ESP32 e la USB della lampada.
- Il bianco caldo **non** è protetto dal limitatore di WLED: impostare il *Global brightness factor* prima di accenderlo.

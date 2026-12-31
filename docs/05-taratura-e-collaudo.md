# 5. Taratura e collaudo

## Perché limitare il bianco

I bianchi hanno solo 10 Ω in serie: a PWM 100% la corrente teorica è di diversi ampere, contro 1,8 A dichiarati per tutta la lampada. **Il limitatore di WLED agisce solo sui LED digitali, non sull'uscita PWM.** Si usa quindi *Global brightness factor*, che riduce anche gli RGB.

| Brightness factor, barra al massimo | PWM del bianco (circa) | Corrente stimata del solo bianco |
|---|---|---|
| 30% | 6% | 0,8 A |
| 40% | 11% | 1,5 A |
| 50% | 18% | 2,5 A |
| 70% | 41% | oltre 5 A |

La corrente è una **stima prudente, non una misura**: circa 72 LED bianchi (numero dedotto dalle foto), ognuno con 10 Ω e circa 0,19 A a PWM pieno.

Il fattore si moltiplica con la barra della luminosità di WLED, che all'accensione parte da metà. La potenza cala molto più in fretta del cursore: con il fattore al 30% e la barra a metà, il bianco è a circa il 2% e può sembrare spento.

## Taratura

1. Tutte e tre le strip montate, preset 2 (solo bianco), barra al massimo.
2. Senza misurare la corrente, il limite prudente è **40%**.
3. Per salire oltre, misurare la corrente con un tester USB tra caricatore e lampada: circa **1,5 A** con il solo bianco, mai oltre 1,8 A.

Bianco e RGB si sommano: evitare preset con entrambi al massimo.

**Perché non si usano i lux:** con il firmware originale erano stati letti 1600 lux a circa 200 mm con un foglio davanti al telefono, ma pochi minuti prima le letture erano 400–600 senza foglio e 80–250 con il foglio. Valori così diversi non sono un riferimento affidabile, e la scheda originale non si può più misurare.

## Collaudo

**Esito, 30/12/2026:** lampada montata e collaudata, tutto funziona. Resta fuori il touch, non in uso. La corrente non risulta misurata: quelle sopra restano stime.

**Valori in uso, riletti dalla lampada il 31/12/2026:** fattore **50%**, limitatore RGB 1200 mA. Il 50% è sopra il limite prudente: è una scelta fatta perché nelle prove la lampada va bene, non il risultato di una misura. Con la barra al massimo la stima è 2,5 A, oltre gli 1,8 A dichiarati; a metà barra è circa 0,6 A. Se cavo, contatti o parte alta scaldano, tornare al 40%.

Lista da seguire per chi rifà il lavoro:

- [ ] un'ora a bianco massimo: cavo, contatti e parte alta al massimo tiepidi. Se scottano, spegnere e abbassare il limite
- [ ] segnale Wi-Fi a lampada chiusa (pagina Info di WLED)
- [ ] touch: un tocco, un solo cambio (rimandato, [non in uso](04-wled.md#touch))
- [ ] telecomando dal divano
- [ ] dopo aver tolto e ridato corrente: spenta, pronta ai comandi

# 5. Taratura e collaudo

## Perché limitare il bianco

I bianchi hanno solo 10 Ω in serie: a PWM 100% la corrente teorica è di diversi ampere, contro 1,8 A dichiarati per tutta la lampada. **Il limitatore di WLED agisce solo sui LED digitali, non sull'uscita PWM.** Si usa quindi *Global brightness factor*, che riduce anche gli RGB.

| Brightness factor | PWM massimo del bianco (circa) |
|---|---|
| 30% | 6% |
| 40% | 11% |
| 50% | 18% |
| 60% | 28% |

La potenza cala molto più in fretta del cursore: con il limite al 30% e il cursore a metà, il bianco è a circa il 2% e può sembrare spento.

## Taratura con il luxmetro

Riferimento, misurato con il firmware originale: **1600 lux** a circa 200 mm, con foglio di carta davanti al telefono (app Fotometro, iPhone). Vale solo come confronto.

1. Tutte e tre le strip montate, preset 2 (solo bianco), luminosità al massimo.
2. Stanza buia, stesso foglio, stessa distanza, stesso caricatore, solo bianco acceso.
3. Parti da 30% e leggi i lux.
4. Sali a piccoli passi fino a circa **1350 lux**. Non superare 1600.

Bianco e RGB si sommano: evitare preset con entrambi al massimo.

## Collaudo

- [ ] un'ora a bianco massimo: cavo, contatti e parte alta al massimo tiepidi. Se scottano, spegnere e abbassare il limite
- [ ] segnale Wi-Fi a lampada chiusa (pagina Info di WLED)
- [ ] touch: un tocco, un solo cambio
- [ ] telecomando dal divano
- [ ] dopo aver tolto e ridato corrente: spenta, pronta al tocco

# 5. Taratura e collaudo

## Perché limitare il bianco

I bianchi hanno solo 10 Ω in serie: a PWM 100% la corrente teorica è di diversi ampere, contro 1,8 A dichiarati per tutta la lampada. **Il limitatore di WLED agisce solo sui LED digitali, non sull'uscita PWM.** Si usa quindi *Global brightness factor*, che riduce anche gli RGB.

| Brightness factor | PWM massimo del bianco (circa) |
|---|---|
| 30% | 6% |
| 40% | 11% |
| 50% | 18% |
| 60% | 28% |

## Taratura con il luxmetro

Riferimento, misurato con il firmware originale: **1600 lux** a circa 200 mm, con foglio di carta davanti al telefono (app Fotometro, iPhone). Vale solo come confronto.

1. Stanza buia, stesso foglio, stessa distanza, stesso caricatore, solo bianco acceso.
2. Parti da 30% con il bianco al massimo e leggi i lux.
3. Sali a piccoli passi fino a circa **1350 lux**. Non superare 1600.

Bianco e RGB si sommano: evitare preset con entrambi al massimo.

## Collaudo

- [ ] un'ora a bianco massimo: cavo, contatti e parte alta al massimo tiepidi. Se scottano, spegnere e abbassare il limite
- [ ] segnale Wi-Fi a lampada chiusa (pagina Info di WLED)
- [ ] touch: un tocco, un solo cambio
- [ ] telecomando dal divano
- [ ] accensione corretta dopo aver tolto e ridato corrente

# Lampada Livarno (LIDL) → WLED

Ricavato dalle foto in [immagini/](immagini/), senza misure elettriche. "Probabile" = da confermare col tester (fase 1).
Piedinatura annotata: [piedinatura_scheda.jpg](piedinatura_scheda.jpg)

## 1. Com'è fatta

```
Base USB ──(+ / −)──> strip 3 ══4 contatti══ strip 2 ══4 contatti══ strip 1 + scheda di controllo
                      (in basso)                                     (in alto)
   +5V e GND salgono  ───────────────────────────────────────────────>
   <───────────────────────────── DATI e M (bianco) scendono dall'alto
```

I 4 contatti tra le strip: **+5V, GND, DATI, M**. L'ordine fisico sul connettore è da verificare.
La base usa solo 2 contatti (+ e −).

| Elemento | Cosa si vede | Conclusione |
|---|---|---|
| LD1…LD23 | 5050 a 4 piedini, freccia dati verso il basso | RGB indirizzabili, quasi certamente tipo WS2812B |
| LED1…LED23 | bianchi caldi, ognuno con 10 Ω | in parallelo a 5 V, **non** indirizzabili: si accendono tutti insieme |
| Pad `DO` | uscita dati, da U1 pin 5 tramite R2 (1 kΩ) | ingresso della catena RGB |
| Pad `M` | va al drain di Q1 | ritorno (−) dei bianchi caldi |
| Q1 | MOSFET "A09T" (AO3400 o equivalente) | regge il PWM a 3,3 V: si riusa |
| U1 | SOP-8 senza sigla | microcontrollore originale: è l'unico pezzo da sostituire |
| U6 | SOT23-6, collegato al disco di rame | touch; la disposizione coincide con un TTP223, malgrado la sigla "DW01" |
| U4 | SOT-23 tra VIN e C2 | regolatore siglato "662K", tipico dei 3,3 V (da confermare misurando U1.2) |

RGB contati, dall'alto verso il basso (**72 in totale**):

| Strip | LED RGB | Indici in WLED |
|---|---|---|
| 1 (in alto) | 23 | 0–22 |
| 2 (centrale) | 25 | 23–47 |
| 3 (in basso) | 24 | 48–71 |

I bianchi caldi non vanno contati per WLED: sono un canale unico.

### Piedini di U1

| Pin | Funzione | Certezza |
|---|---|---|
| 1 | uscita touch (da U6) | **misurato**: riposo 0,1 V, breve impulso alto al tocco (il tester ne legge circa 1,8 V) |
| 2 | VDD | **misurato: 3,3 V** |
| 3 | uscita ricevitori IR | **misurato**: piedino del ricevitore più vicino a `DO` |
| 4 | GND | **misurato** |
| 5 | dati RGB → R2 (1 kΩ) → `DO` | **misurato** |
| 6 | uscita del secondo ricevitore IR (lato LED) | **misurato**: 3,3 V a riposo, 6 MΩ verso U1.2, quindi non è l'alimentazione |
| 7 | PWM bianco → R9 (1 kΩ) → gate Q1 | **misurato** |
| 8 | audio dal microfono amplificato | probabile |

## 2. Idea del progetto

Tenere la scheda originale come "scheda I/O", togliere solo U1 e portare i suoi segnali all'ESP32-C3.
Si riusano MOSFET, touch, ricevitori IR e telecomando.

### Cablaggio

Tutti i fili stanno sullo stesso lato del SuperMini.

| ESP32-C3 | Scheda lampada | Note |
|---|---|---|
| 5V | `VIN` | condensatore 470 µF / 10 V tra VIN e GND |
| G | `−` | |
| GPIO4 | piazzola U1.5 | dati RGB |
| GPIO3 | piazzola U1.7 | PWM bianco. R3 (10 kΩ) lo tiene spento all'avvio |
| GPIO1 | piazzola U1.1 | touch |
| GPIO0 | piazzola U1.6 | IR lato LED (frontale). U1.3 è quello posteriore: non unirli direttamente |

- GPIO 2, 8 e 9 sono da evitare: servono all'avvio.
- U1.2 misura **3,3 V**: IR e touch non richiedono partitori verso l'ESP32.
- Se i LED sfarfallano, il segnale dati a 3,3 V è debole: aggiungere un 74AHCT1G125 alimentato a 5 V.

## 3. I tre punti critici

### a) Spazio: clip esterna stampata in 3D
Il SuperMini (18 mm) non entra nel tubo (17,7 mm esterni). Sta quindi in una **clip a "C"** agganciata dietro al pezzo di plastica nera, sotto il tappino touch: vedi [stampa3d/](stampa3d/).

| Misura rilevata | Valore |
|---|---|
| Diametro del pezzo nero | 17,7 mm |
| Lunghezza, tappino escluso | 56,6 mm |
| Tappino touch | 8 mm |
| Fessura | 9,9 mm |

- **Clip:** 23 mm di larghezza, 45 mm di altezza, sporge circa 12 mm dietro il tubo.
- **Posizione:** bordo superiore 1 mm sotto il tappino, così i ricevitori IR restano liberi.
- **Interno:** ESP32 con antenna in alto e USB-C in basso; sotto, il condensatore (massimo 8 × 11,5 mm).
- **Coperchio:** scorre dall'alto e si chiude a scatto. Per usare la USB-C si toglie il coperchio e si sposta il condensatore.
- **Foro per i fili:** 5 mm, al centro del retro, **30 mm sotto il bordo inferiore del tappino**.

### b) Corrente del bianco caldo: va limitata
Con 10 Ω per LED, a PWM 100% la corrente teorica è di vari ampere. L'etichetta dice 9 W (1,8 A), quindi il firmware originale quasi certamente limita il PWM.
**Il limitatore di corrente di WLED vale solo per i LED digitali, non per l'uscita PWM.** Si usa quindi *Global brightness factor* nelle impostazioni LED:

| Brightness factor | PWM bianco massimo (circa) |
|---|---|
| 30% | 6% |
| 40% | 11% |
| 50% | 18% |
| 60% | 28% |
| 70% | 41% |

Si parte da 30% e si sale misurando, senza superare la lampada originale. Il fattore riduce anche gli RGB.

**Taratura senza tester USB.** I LED sono gli stessi, quindi a parità di luce la corrente media è circa la stessa. Con un'app luxmetro si misura il bianco massimo originale, a stanza buia, telefono fermo e stesso caricatore. Dopo la modifica si parte da brightness factor 30% e si sale fino a circa l'85% del valore originale (1600 lux a 200 mm): **obiettivo circa 1350 lux, massimo 1600** (stesso foglio, stesso punto, stessa distanza, stessa app: il valore serve solo come confronto).

**Bianco e RGB insieme si sommano.** La lampada è dichiarata per 9 W (1,8 A) e cavo e contatti sono dimensionati di conseguenza. Il limitatore di WLED vede solo gli RGB: per questo è impostato a 1000 mA, e conviene evitare preset con bianco e RGB entrambi al massimo.

### c) Microfono: non riutilizzabile con il C3
Su ESP32-C3 WLED accetta solo microfoni digitali I2S. Per gli effetti musicali serve un INMP441 (3 GPIO in più), oppure un ESP32 classico con il microfono analogico.

## 4. Fasi di lavoro

### Fase 1 – Misure, con la lampada ancora originale
- [x] Misurare il pezzo superiore (vedi 3a).
- [ ] Stampare la clip e provarla a vuoto, prima di forare.
- [x] Contare gli RGB sulle tre strip: 23 + 25 + 24 = 72.
- [x] Luminosità originale a bianco massimo: **1600 lux** costanti a circa 200 mm, **con foglio di carta davanti al telefono**, app Fotometro su iPhone (sostituisce le prime letture, sbagliate)
- [x] Tensione tra U1.2 e GND: **3,3 V**
- [ ] U1.1: cambia toccando il disco? A riposo **____ V**, toccato **____ V**. Cambia solo durante il tocco o resta commutato?
- [x] A lampada scollegata: U1.4 ↔ `−`; U1.3 ↔ uscita IR; U1.5 ↔ `DO` 1 kΩ; U1.7 ↔ gate di Q1 1 kΩ.
- [ ] Ordine dei 4 contatti di BT1 (utile solo per lavorare sulle strip separate).

### Fase 2 – Prova RGB senza dissaldare U1 (riuscita il 24/12/2026)
- [x] WLED sul C3: WS281x, GPIO4, 72 LED, GRB.
- [x] Lampada alimentata dalla sua USB, ESP32 a parte. Collegati **solo** `−` → G e `DO` → GPIO4, senza resistenza in serie e senza unire i 5 V.
- [x] RGB comandati da WLED.
- [x] A lampada spenta `DO` legge circa 0,6 V: valore accettabile, U1 non tiene alta la linea.
- [x] Avviso di Windows "sovratensione sulla porta USB": la lampada era alimentata dal PC con bianco caldo e RGB accesi insieme. Causa quasi certa: troppa corrente per la porta. Usare solo un caricatore.

### Fase 3 – Modifica
- [x] **Prima di togliere U1:** misurare la luminosità a bianco massimo con il firmware originale (fase 1). Dopo non sarà più possibile.
- [x] U1 dissaldato, piazzole integre ([foto](immagini/IMG_3111.jpg)).
- [x] U1.6 confermato come uscita IR del lato LED.
- [ ] Touch su GPIO1: provare *Pushbutton inverted*; se l'impulso è troppo breve (< 50 ms) assegnare lo stesso preset `{"on":"t"}` a pressione breve, lunga e doppia.
- [x] Strip 1 sul tavolo: tensioni misurate su U1.1, U1.2, U1.3 e U1.6.
- [ ] Verificare che non ci siano corti tra le piazzole e tra VIN e GND.
- [ ] Con la scheda **estratta**, praticare il foro da 5 mm e togliere le sbavature.
- [ ] Saldare i 6 fili (sottili, 30 AWG; almeno 26 AWG per 5V e GND) e il condensatore, passandoli dal foro e dalla feritoia della clip prima di saldarli all'ESP32.
- [ ] Prima accensione con brightness factor al 30%, poi taratura con il luxmetro (vedi 3b).

Dopo la modifica non collegare insieme la USB del PC e quella della lampada: si aggiorna via Wi-Fi.

### Fase 4 – Configurazione WLED
- [ ] Uscita 1: WS281x, GPIO4, inizio 0, lunghezza 72, limitatore attivo a 1000 mA.
- [ ] Uscita 2: PWM White, GPIO3, inizio 72, lunghezza 1.
- [ ] Due segmenti: "RGB" (inizio 0, fine 72) e "Bianco caldo" (inizio 72, fine 73).
- [ ] Pulsante: GPIO1, *Pushbutton inverted* se il touch dà un impulso alto (caso più probabile).
- [ ] IR: GPIO0, tipo *JSON remote*. I codici del telecomando si leggono premendo i tasti e si mappano in `ir.json`.
- [ ] Preset di avvio, poi integrazione WLED in Home Assistant (la rileva da sola).

### Fase 5 – Collaudo
- [ ] Un'ora a bianco massimo: luminosità ≤ originale; Q1, contatti e cavo al massimo tiepidi.
- [ ] Segnale Wi-Fi a lampada chiusa (pagina Info di WLED).
- [ ] Alimentatore USB da 5 V / 3 A, non la porta di un PC.

## 5. Materiale

ESP32-C3 (presente) · condensatore 470 µF 10 V (max 8 × 11,5 mm) · clip stampata (circa 11 g di PETG) · resistenza 330 Ω · filo sottile · nastro Kapton · app luxmetro sul telefono · alimentatore 5 V / 3 A.
Solo se servono: 74AHCT1G125, resistenze 10 k/20 k, INMP441.

## Fonti

- Sorgente WLED v16.0.1: limitatore solo su uscite digitali, curva del PWM, IR incluso nella build C3, microfono analogico escluso su C3 – https://github.com/wled/WLED/tree/v16.0.1
- Microfoni supportati: https://kno.wled.ge/advanced/audio-reactive/
- Telecomando JSON: https://kno.wled.ge/interfaces/json-ir/json_infrared/
- Piedinatura TTP223: https://components101.com/ics/ttp223-single-channel-touch-detector-ic

# Clip per ESP32-C3 SuperMini

![Anteprima](anteprima.png)

| File | Uso |
|---|---|
| [clip_esp32.3mf](clip_esp32.3mf) | **da usare**: i due pezzi già orientati, per Bambu Studio |
| [clip.stl](clip.stl), [coperchio.stl](coperchio.stl) | gli stessi pezzi separati |
| [sorgenti/](sorgenti/) | modello parametrico (Partdown), quote in mm |

## Stampa

1. Apri `clip_esp32.3mf` in Bambu Studio e scegli **la tua stampante**, ugello 0,4 mm e PETG: il file non contiene un profilo stampante.
2. Controlla: strato 0,2 mm, 3 pareti, riempimento 30%, **supporti disattivati**.
3. Imposta un brim sul coperchio, che si stampa in piedi.
4. Piatto PEI ruvido, adatto al PETG.

Prova di affettatura con profilo P1S e PETG generico: nessun errore, circa 52 minuti e 9,7 g. Con altre stampanti cambia.

Non usare filamenti con carbonio o metallo: schermano il Wi-Fi.

## Dopo la prima stampa

| Problema | Correzione |
|---|---|
| Presa lenta sul tubo | un punto di silicone neutro o di biadesivo per lato |
| Presa troppo stretta | aumentare `tube_d` di 0,1–0,2 mm in `clip.part.txt` |
| Coperchio duro | aumentare `play` di 0,05–0,1 mm in `lid.part.txt` |
| Coperchio lento | stampare i due coperchi più stretti in [prova-coperchi/](prova-coperchi/), oppure un pezzetto di nastro nella guida |

Misure: 23 mm di larghezza, 45 mm di altezza, sporge circa 12 mm dietro il tubo.

**Prima stampa, 24/12/2026** (`tube_d` 17,8, `play` 0,25): la clip va abbastanza bene sul tubo, meglio con un punto di colla. Il coperchio si sfila un po' facilmente, ma è accettabile: si infila dall'alto, quindi a lampada in piedi il peso lo tiene chiuso.

**Montaggio definitivo, 30/12/2026:** la clip stampata è montata sulla lampada, collaudo riuscito.

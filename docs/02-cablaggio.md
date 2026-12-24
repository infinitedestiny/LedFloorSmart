# 2. Cablaggio

![Schema dei collegamenti](../immagini/schema-collegamenti.png)

| ESP32-C3 | Scheda lampada | Funzione |
|---|---|---|
| `5V` | `VIN` | alimentazione |
| `G` | `−` | massa |
| `4` | `DO` | dati RGB |
| `3` | U1 piazzola 7 | PWM bianco caldo |
| `1` | U1 piazzola 1 | touch |
| `0` | U1 piazzola 6 | telecomando, ricevitore frontale |

Tutti i pin sono sullo stesso lato del SuperMini. Condensatore da 470 µF / 10 V tra `VIN` e `−`, rispettando la polarità.

## Attenzioni

- **Una sola alimentazione alla volta.** Con `5V` collegato a `VIN`, non attaccare insieme la USB del PC e quella della lampada.
- **Usa un caricatore, non la porta del PC**, quando i LED sono accesi: bianco e RGB insieme superano ciò che la porta può dare.
- **Solo 5 V.** Tensioni maggiori danneggiano LED ed ESP32.
- **Non unire le piazzole 3 e 6.** Per usare anche il ricevitore posteriore servono due diodi Schottky.
- **Dati collegati direttamente**, senza resistenza in serie: così è stata fatta la prova riuscita.
- **Touch:** se il segnale è incerto, aggiungere 10 kΩ tra le piazzole 1 e 2.

## Se una piazzola si stacca

| Segnale | Punto alternativo |
|---|---|
| Bianco | lato di R9 collegato al pin 7 |
| IR frontale | piedino di uscita del ricevitore lato LED |
| Touch | pin 1 di U6, accanto al pallino |

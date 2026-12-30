# 2. Cablaggio

![Schema dei collegamenti](../immagini/schema-collegamenti.png)

| ESP32-C3 | Scheda lampada | Funzione |
|---|---|---|
| `5V` | `VIN` | alimentazione |
| `G` | `−` | massa |
| `4` | `DO` | dati RGB |
| `3` | U1 piazzola 7 | PWM bianco caldo |
| `1` | U1 piazzola 1 | touch, [per ora non in uso](04-wled.md#touch) |
| `0` | U1 piazzola 3 | telecomando, entrambi i ricevitori |

Tutti i pin sono sullo stesso lato del SuperMini. Condensatore da 470 µF / 10 V tra `VIN` e `−`, rispettando la polarità.

## Attenzioni

- **Una sola alimentazione alla volta.** Con `5V` collegato a `VIN`, non attaccare insieme la USB del PC e quella della lampada.
- **Usa un caricatore, non la porta del PC**, quando i LED sono accesi: bianco e RGB insieme superano ciò che la porta può dare.
- **Solo 5 V.** Tensioni maggiori danneggiano LED ed ESP32.
- **Piazzola 6 scollegata:** la funzione non è nota. I due ricevitori IR sono già uniti sulla piazzola 3, quindi basta un filo.
- **Dati collegati direttamente**, senza resistenza in serie: così è stata fatta la prova riuscita.
- **Touch:** nessuna resistenza aggiuntiva. WLED usa quella interna verso massa.

## Se una piazzola si stacca

| Segnale | Punto alternativo |
|---|---|
| Bianco | lato di R9 collegato al pin 7 |
| IR | gamba di uscita di uno dei due ricevitori: sul retro quella lato `DO`, sul lato LED quella opposta |
| Touch | pin 1 di U6, accanto al pallino |

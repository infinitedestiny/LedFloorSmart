# 3. Stampa e montaggio

L'ESP32 (18 mm) non entra nel tubo (17,7 mm esterni). Sta in una clip a "C" dietro al pezzo di plastica nera, sotto il tappino touch. File e parametri: [stampa3d/](../stampa3d/).

## Materiale

- ESP32-C3 SuperMini
- clip e coperchio stampati, circa 10 g di PETG
- condensatore 470 µF / 10 V, massimo 8 × 11,5 mm
- filo sottile: 30 AWG per i segnali, 26 AWG per 5 V e massa
- nastro Kapton, flussante, alcool isopropilico
- alimentatore USB 5 V, 3 A
- biadesivo sottile o silicone neutro, per tenere ferma la clip

## Prima di forare

1. Stampa la clip e provala a vuoto sul tubo: deve agganciarsi senza forzare.
2. Controlla che l'ESP32 entri nel vano e che il coperchio scorra e scatti.
3. Prova tutta l'elettronica **sul tavolo**, con la sola strip 1: RGB, bianco, touch, telecomando.

## Foro

- 5 mm, al centro del retro del pezzo nero.
- **30 mm sotto il bordo inferiore del tappino touch.**
- Da fare con la scheda **estratta**, togliendo poi le sbavature.

## Montaggio

1. Salda i fili sulla scheda e fissali con Kapton, così non tirano sulle piazzole.
2. Rimetti la scheda nel tubo facendo uscire i fili dal foro.
3. Passa i fili nella feritoia della clip e aggancia la clip, con il bordo circa 1 mm sotto il tappino.
4. Salda i fili all'ESP32 e il condensatore.
5. Inserisci l'ESP32 con **antenna (componente rosso) in alto** e USB-C in basso; il condensatore va sotto.
6. Prima di chiudere, verifica che `VIN` e `−` non siano in corto.
7. Fai scorrere il coperchio dall'alto fino allo scatto.
8. **Solo a collaudo finito**, blocca la clip con un punto di silicone neutro o di biadesivo per lato, tra clip e tubo, lontano da foro e fili. Niente colla cianoacrilica: per estrarre la scheda la clip deve potersi staccare.

Per usare di nuovo la USB-C: scollega la lampada, togli il coperchio e sposta il condensatore. Gli aggiornamenti normali si fanno via Wi-Fi.

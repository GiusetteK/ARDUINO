# Gioco dei riflessi

Un gioco per Arduino UNO/Elegoo UNO: dopo un'attesa casuale si accende uno dei tre LED. Premi il pulsante collegato a quel LED il più velocemente possibile. Lo sketch segnala le partenze anticipate, tiene il conto delle risposte corrette e mostra i tempi e il risultato nel Monitor Seriale.

## Componenti

- 1 × Arduino UNO o Elegoo UNO
- 3 × LED
- 3 × resistenze da 220–330 Ω (una per ogni LED)
- 3 × pulsanti
- 1 × breadboard
- Fili jumper
- Cavo USB per programmare la scheda e aprire il Monitor Seriale

## Collegamenti

| Elemento | Collegamento |
|---|---|
| LED 1 | Arduino D8 → resistenza → anodo (gamba lunga); catodo (gamba corta) → GND |
| LED 2 | Arduino D9 → resistenza → anodo; catodo → GND |
| LED 3 | Arduino D10 → resistenza → anodo; catodo → GND |
| Pulsante 1 | Un lato → Arduino D2; lato opposto → GND |
| Pulsante 2 | Un lato → Arduino D3; lato opposto → GND |
| Pulsante 3 | Un lato → Arduino D4; lato opposto → GND |

Ogni LED deve avere la propria resistenza in serie. I pulsanti usano le resistenze di pull-up interne di Arduino (`INPUT_PULLUP`), quindi non servono resistenze esterne: premendo un pulsante il relativo ingresso va a GND. Monta ciascun pulsante a cavallo della scanalatura centrale della breadboard e controlla che i due lati scelti siano opposti. Tutti i collegamenti GND devono condividere la massa di Arduino. Scollega l'USB prima di modificare il cablaggio.

## Avvio

1. Apri `gioco_riflessi.ino` nell'IDE Arduino e seleziona la scheda UNO e la porta corretta.
2. Carica lo sketch.
3. Apri il Monitor Seriale a **9600 baud**.
4. Segui il messaggio del gioco: aspetta che si accenda un LED, poi premi il pulsante con lo stesso numero (LED 1 con pulsante 1, e così via).

Una pressione durante l'attesa casuale viene segnalata come partenza anticipata; il gioco ripete quel turno. Ogni partita dura 10 turni. Al termine il Monitor Seriale mostra quante risposte sono corrette e il miglior tempo; per iniziare una nuova partita premi il pulsante di reset di Arduino.

## Sketch

Lo sketch usa solo funzioni incluse nell'IDE Arduino; non servono librerie aggiuntive. I pin e il numero di turni si possono modificare all'inizio del file.

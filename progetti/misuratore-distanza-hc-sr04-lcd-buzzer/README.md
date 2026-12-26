# Misuratore di distanza HC-SR04 con LCD e buzzer

Progetto per Arduino UNO/Elegoo UNO: misura la distanza con un sensore HC-SR04, la mostra su un display LCD 16×2 e usa un buzzer passivo per avvisare quando un oggetto si trova entro 50 cm. I beep diventano più ravvicinati man mano che l'oggetto si avvicina.

## Componenti

- 1 × Arduino UNO o Elegoo UNO
- 1 × sensore a ultrasuoni HC-SR04
- 1 × display LCD 1602 compatibile HD44780, interfaccia parallela a 16 pin (non I2C)
- 1 × potenziometro da 10 kΩ per il contrasto LCD
- 1 × buzzer passivo
- 1 × breadboard
- Fili jumper
- Resistenza da 220–330 Ω per la retroilluminazione LCD, se il modulo non ne include già una

## Collegamenti

### LCD 1602

| Pin LCD | Segnale | Collegamento |
|---|---|---|
| 1 | VSS | GND |
| 2 | VDD | 5V |
| 3 | VO | Pin centrale del potenziometro da 10 kΩ |
| 4 | RS | Arduino D7 |
| 5 | RW | GND |
| 6 | E | Arduino D8 |
| 11 | D4 | Arduino D9 |
| 12 | D5 | Arduino D10 |
| 13 | D6 | Arduino D11 |
| 14 | D7 | Arduino D12 |
| 15 | A / LED+ | 5V tramite resistenza se richiesta dal modulo |
| 16 | K / LED− | GND |

I pin esterni del potenziometro vanno a 5V e GND. Se il contrasto è troppo basso o alto, ruota il potenziometro. I pin LCD 7–10 non si collegano.

### HC-SR04

| Pin sensore | Collegamento |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | Arduino D2 |
| ECHO | Arduino D3 |

### Buzzer passivo

Collega il terminale `+` al pin Arduino D4 e il terminale `−` a GND. Se il componente non è marcato, verifica la polarità nella documentazione del kit.

Condividi la stessa massa: GND di Arduino, LCD, HC-SR04 e buzzer devono essere collegati insieme. Scollega l'USB prima di modificare il cablaggio.

## Sketch

Apri `misuratore_distanza.ino` nell'IDE Arduino. Usa una scheda UNO: non sono necessarie librerie aggiuntive oltre a `LiquidCrystal`, inclusa nell'IDE.

La soglia d'allarme è impostata a 50 cm; per modificarla cambia `SOGLIA_BUZZER_CM` nello sketch.

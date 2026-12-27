# HC-SR04 distance meter with LCD and buzzer

This Arduino UNO/Elegoo UNO project measures distance with an HC-SR04 ultrasonic sensor, displays it on a 16×2 LCD, and uses a passive buzzer to alert when an object is within 50 cm. The beeps become more frequent as the object gets closer.

## Components

- 1 × Arduino UNO or Elegoo UNO
- 1 × HC-SR04 ultrasonic sensor
- 1 × 1602 LCD compatible with the HD44780 controller, 16-pin parallel interface (not I2C)
- 1 × 10 kΩ potentiometer for LCD contrast
- 1 × passive buzzer
- 1 × breadboard
- Jumper wires
- 220–330 Ω resistor for the LCD backlight, if the module does not include one

## Wiring

### 1602 LCD

| LCD pin | Signal | Connection |
|---|---|---|
| 1 | VSS | GND |
| 2 | VDD | 5V |
| 3 | VO | Center pin of the 10 kΩ potentiometer |
| 4 | RS | Arduino D7 |
| 5 | RW | GND |
| 6 | E | Arduino D8 |
| 11 | D4 | Arduino D9 |
| 12 | D5 | Arduino D10 |
| 13 | D6 | Arduino D11 |
| 14 | D7 | Arduino D12 |
| 15 | A / LED+ | 5V through a resistor if required by the module |
| 16 | K / LED− | GND |

The outer potentiometer pins connect to 5V and GND. If the contrast is too low or too high, rotate the potentiometer. LCD pins 7–10 are not connected.

### HC-SR04

| Sensor pin | Connection |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | Arduino D2 |
| ECHO | Arduino D3 |

### Passive buzzer

Connect the `+` terminal to Arduino pin D4 and the `−` terminal to GND. If the component is unmarked, check the kit documentation for its polarity.

Share a common ground: the GND connections for the Arduino, LCD, HC-SR04, and buzzer must be joined together. Disconnect the USB cable before changing the wiring.

## Sketch

Open `distance_meter.ino` in the Arduino IDE. Use an UNO board: no additional libraries are needed beyond `LiquidCrystal`, which is included with the IDE.

The alarm threshold is set to 50 cm. To change it, modify `BUZZER_THRESHOLD_CM` in the sketch.

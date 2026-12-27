# Simon Says with LCD

This Arduino UNO/Elegoo UNO memory game flashes a sequence of three colored LEDs. Repeat the sequence using the matching buttons; each successful round adds another color. The LCD shows the current level and game status.

## Components

- 1 × Arduino UNO or Elegoo UNO
- 1 × 16×2 LCD with an HD44780-compatible parallel interface
- 1 × 10 kΩ potentiometer for LCD contrast
- 3 × LEDs (red, yellow, and blue)
- 3 × 220–330 Ω resistors (one per LED)
- 3 × push buttons
- 1 × breadboard
- Jumper wires
- USB cable to program the board

## Wiring

### LCD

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

Connect the potentiometer's outer pins to 5V and GND. LCD pins 7–10 are not connected.

### LEDs and buttons

| Component | Connection |
|---|---|
| Red LED | Arduino D5 → resistor → anode (long leg); cathode (short leg) → GND |
| Yellow LED | Arduino D6 → resistor → anode; cathode → GND |
| Blue LED | Arduino D13 → resistor → anode; cathode → GND |
| Red button | One side → Arduino D4; opposite side → GND |
| Yellow button | One side → Arduino D3; opposite side → GND |
| Blue button | One side → Arduino D2; opposite side → GND |

Each LED needs its own series resistor. The buttons use internal pull-ups (`INPUT_PULLUP`), so no external resistors are needed; pressing a button connects its input to GND. Place each button across the breadboard's center channel. All components must share Arduino GND. Disconnect USB power before changing the wiring.

The LED pins are D5, D6, and D13 so they do not conflict with the LCD's D7–D12 connections.

## Run

1. Open `simon_says_lcd.ino` in the Arduino IDE and select the UNO board and correct port.
2. Upload the sketch.
3. Press any color button to start.
4. Watch the LED sequence, then repeat it with the matching color buttons. Each round adds one step. A wrong button ends the game; press any button to start over.

The game supports up to 20 steps. The sketch uses the `LiquidCrystal` library included with the Arduino IDE; no additional libraries are required.

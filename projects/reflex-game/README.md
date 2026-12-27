# Reflex game

This Arduino UNO/Elegoo UNO game waits a random amount of time, then lights one of three LEDs. Press the button connected to that LED as quickly as possible. The sketch detects false starts, counts correct answers, and reports reaction times and the result in the Serial Monitor.

## Components

- 1 × Arduino UNO or Elegoo UNO
- 3 × LEDs
- 3 × 220–330 Ω resistors (one per LED)
- 3 × push buttons
- 1 × breadboard
- Jumper wires
- USB cable to program the board and open the Serial Monitor

## Wiring

| Component | Connection |
|---|---|
| LED 1 | Arduino D8 → resistor → anode (long leg); cathode (short leg) → GND |
| LED 2 | Arduino D9 → resistor → anode; cathode → GND |
| LED 3 | Arduino D10 → resistor → anode; cathode → GND |
| Button 1 | One side → Arduino D2; opposite side → GND |
| Button 2 | One side → Arduino D3; opposite side → GND |
| Button 3 | One side → Arduino D4; opposite side → GND |

Each LED must have its own resistor in series. The buttons use Arduino's internal pull-up resistors (`INPUT_PULLUP`), so no external resistors are needed: pressing a button connects the corresponding input to GND. Place each button across the breadboard's center channel and verify that the two selected sides are opposite. All GND connections must share the Arduino ground. Disconnect the USB cable before changing the wiring.

## Setup

1. Open `reflex_game.ino` in the Arduino IDE and select the UNO board and the correct port.
2. Upload the sketch.
3. Open the Serial Monitor at **9600 baud**.
4. Follow the game messages: wait for an LED to light, then press the button with the matching number (LED 1 with button 1, and so on).

A press during the random waiting period is reported as a false start, and the turn repeats. Each game lasts 10 turns. At the end, the Serial Monitor shows the number of correct answers and the best time. To start another game, press the reset button on the Arduino.

## Sketch

The sketch uses only functions included with the Arduino IDE; no additional libraries are required. The pins and number of turns can be changed at the beginning of the file.

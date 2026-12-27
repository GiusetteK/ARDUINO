# Reflex game

This Arduino UNO/Elegoo UNO game waits a random amount of time, then lights one of three LEDs. Press the matching color button as quickly as possible. The sketch reports whether the answer was correct and the reaction time in the Serial Monitor, then starts the next round.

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
| Red LED | Arduino D13 → resistor → anode (long leg); cathode (short leg) → GND |
| Yellow LED | Arduino D12 → resistor → anode; cathode → GND |
| Blue LED | Arduino D11 → resistor → anode; cathode → GND |
| Red button | One side → Arduino D4; opposite side → GND |
| Yellow button | One side → Arduino D3; opposite side → GND |
| Blue button | One side → Arduino D2; opposite side → GND |

Each LED must have its own resistor in series. The buttons use Arduino's internal pull-up resistors (`INPUT_PULLUP`), so no external resistors are needed: pressing a button connects the corresponding input to GND. Place each button across the breadboard's center channel and verify that the two selected sides are opposite. All GND connections must share the Arduino ground. Disconnect the USB cable before changing the wiring.

## Setup

1. Open `reflex_game.ino` in the Arduino IDE and select the UNO board and the correct port.
2. Upload the sketch.
3. Open the Serial Monitor at **9600 baud**.
4. Follow the game messages: wait for an LED to light, then press the button with the matching color.

The random wait is between one and four seconds. After each press, the Serial Monitor reports whether it was correct and the reaction time. The game then repeats automatically.

## Sketch

The sketch uses only functions included with the Arduino IDE; no additional libraries are required. The pin assignments are defined at the beginning of the file.

# Joystick coordinates

This Arduino UNO/Elegoo UNO project reads the X and Y axes of a joystick module and its built-in push button. It prints the readings to the Serial Monitor at 9600 baud.

## Components

- 1 × Arduino UNO or Elegoo UNO
- 1 × analog joystick module with `VCC`, `GND`, `VRx`, `VRy`, and `SW` pins
- Jumper wires
- USB cable to program the board and open the Serial Monitor

## Wiring

| Joystick pin | Arduino connection |
|---|---|
| VCC | 5V |
| GND | GND |
| VRx | A0 |
| VRy | A1 |
| SW | D2 |

The sketch enables Arduino's internal pull-up resistor for the switch (`INPUT_PULLUP`), so no external resistor is needed. The switch reading is `1` when released and `0` when pressed.

## Run

1. Open `joystick_coordinates.ino` in the Arduino IDE and select the UNO board and correct port.
2. Upload the sketch.
3. Open the Serial Monitor at **9600 baud**.
4. Move the joystick and press its button to observe the X, Y, and switch readings.

The analog axis values typically range from 0 to 1023 on an UNO, with a center value near 512. Exact readings and center position vary between joystick modules.

## Sketch

The sketch uses the Arduino core only; no additional libraries are required.

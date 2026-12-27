# Joystick LCD menu

This Arduino UNO/Elegoo UNO project displays joystick readings on a 16×2 LCD. Press the joystick's built-in button to switch between the coordinate and direction screens. After five seconds with the stick centered and no button press, the LCD shows the idle menu.

## Components

- 1 × Arduino UNO or Elegoo UNO
- 1 × 16×2 LCD with an HD44780-compatible parallel interface
- 1 × 10 kΩ potentiometer for LCD contrast
- 1 × analog joystick module with `VCC`, `GND`, `VRx`, `VRy`, and `SW` pins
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

Connect the potentiometer's outer pins to 5V and GND. Adjust it for readable contrast. LCD pins 7–10 are not connected.

### Joystick

| Joystick pin | Arduino connection |
|---|---|
| VCC | 5V |
| GND | GND |
| VRx | A0 |
| VRy | A1 |
| SW | D2 |

The LCD and joystick can share Arduino's 5V and GND through the breadboard power rails. Check whether the rails are split before using them. The joystick switch uses the internal pull-up resistor (`INPUT_PULLUP`), so it needs no external resistor; its state is LOW while pressed.

Disconnect USB power before changing the wiring. Ensure all components share Arduino GND.

## Run

1. Open `joystick_lcd_menu.ino` in the Arduino IDE and select the UNO board and correct port.
2. Upload the sketch.
3. Press the joystick button to switch between **Joystick values** and **Direction**.
4. Leave the stick centered and do not press the button; after five seconds, the display returns to **Joystick menu**.

The axis thresholds are set to 350 and 650. Joystick modules vary, so adjust these values if the direction screen does not match your stick's range or center.

## Sketch

The sketch uses the `LiquidCrystal` library included with the Arduino IDE; no additional libraries are required.

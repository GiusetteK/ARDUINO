# Simulated Wi-Fi network list

This Arduino UNO/Elegoo UNO project displays a fictional Wi-Fi network list on a 16×2 LCD. Use the joystick left and right to select an entry, push it up to run a pretend scan, and push up again to return to the list. Press the joystick button to turn the demo display on or off.

**This is an offline display demo only.** It does not contain a Wi-Fi radio, scan for real networks, connect to networks, or transmit anything. All network names, signal strengths, channels, and scan results are fictional sample data.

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

Connect the potentiometer's outer pins to 5V and GND. LCD pins 7–10 are not connected.

### Joystick

| Joystick pin | Arduino connection |
|---|---|
| VCC | 5V |
| GND | GND |
| VRx | A0 |
| VRy | A1 |
| SW | D2 |

The LCD and joystick can share 5V and GND through the breadboard power rails. Check whether the rails are split. The switch uses the Arduino's internal pull-up resistor (`INPUT_PULLUP`), so no external resistor is needed; do not connect `SW` to 5V. All components must share Arduino GND. Disconnect USB power before changing wiring.

## Run

1. Open `wifi_network_simulator.ino` in the Arduino IDE and select the UNO board and correct port.
2. Upload the sketch.
3. Press the joystick button to turn the demo on. Press it again to turn the display off.
4. With the demo on, push left or right to browse entries. Return the stick to center between movements.
5. Push up to show a three-second simulated scan; push up again to return to the selected network. Return the stick to center before the next movement.

The sketch assumes pushing the joystick up makes the `VRy` reading fall below 350. If your module reports a high value when pushed up, change the `Y_UP_THRESHOLD` comparison as noted in the sketch. The fictional networks are `CasaHI-FI4`, `ReteLab`, `ROOMNet`, `IoT_SNET`, and `z0neWiFi`.

## Sketch

The sketch uses the `LiquidCrystal` library included with the Arduino IDE; no additional libraries are required.

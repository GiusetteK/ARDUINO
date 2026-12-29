# Tilt switch alarm

This Arduino UNO/Elegoo UNO project uses a two-pin tilt ball switch to detect movement. At startup, the sketch records the switch's resting state. If the state changes, the alarm latches on: a passive buzzer sounds and an LED flashes until the Arduino is reset or its power is cycled.

## Components

- 1 × Arduino UNO, Elegoo UNO, or Arduino UNO R4 WiFi
- 1 × two-pin tilt ball switch
- 1 × passive piezo buzzer
- 1 × LED
- 1 × 220–330 Ω resistor for the LED
- Breadboard and jumper wires
- USB cable to program and power the board

## Wiring

| Component | Arduino connection |
|---|---|
| Tilt switch, one pin | D2 |
| Tilt switch, other pin | GND |
| Passive buzzer, positive pin | D8 |
| Passive buzzer, negative pin | GND |
| LED anode (long leg) | D9 through a 220–330 Ω resistor |
| LED cathode (short leg) | GND |

The sketch uses the internal pull-up resistor on D2, so the tilt switch needs no external resistor. The switch can be either open or closed while still; the sketch detects a change from whichever state it reads at startup. Use a small passive piezo buzzer suitable for a microcontroller pin, not a high-current buzzer.

## Run

1. Open `tilt_switch_alarm.ino` in the Arduino IDE and select the UNO-compatible board and correct port.
2. Place the sensor in its resting position, keep it still, and upload the sketch. The resting state is sampled at startup.
3. Move or tilt the sensor to trigger the alarm.
4. Return the sensor to its resting position, then press the Arduino reset button or cycle its power to silence and re-arm it.

The alarm is armed immediately after startup, so keep the sensor still while powering up. No additional library is required.

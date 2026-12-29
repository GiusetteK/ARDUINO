# Automatic night light

This Arduino UNO/Elegoo UNO project reads a photoresistor (LDR) and turns an LED on when the surrounding light level falls below a threshold. It uses hysteresis so the LED does not flicker when the light is near that threshold.

## Components

- 1 × Arduino UNO, Elegoo UNO, or Arduino UNO R4 WiFi
- 1 × photoresistor (LDR)
- 1 × 10 kΩ resistor for the LDR voltage divider
- 1 × LED
- 1 × 220–330 Ω resistor for the LED
- Breadboard and jumper wires
- USB cable to program the board and open the Serial Monitor

## Wiring

| Component | Arduino connection |
|---|---|
| LDR | One leg → 5V; other leg → A0 |
| 10 kΩ resistor | One leg → A0; other leg → GND |
| LED anode (long leg) | D9 through a 220–330 Ω resistor |
| LED cathode (short leg) | GND |

The LDR and 10 kΩ resistor form a voltage divider. With this wiring, the analog reading generally falls as the environment gets darker. The LED must have a series resistor to limit current. Disconnect USB power while changing the wiring.

## Run and calibrate

1. Open `ldr_led_automatic.ino` in the Arduino IDE and select the UNO-compatible board and correct port.
2. Upload the sketch.
3. Open the Serial Monitor at **9600 baud** and note the A0 values in bright light and in darkness.
4. Adjust `DARK_THRESHOLD` and `LIGHT_THRESHOLD` near the top of the sketch if needed. Set `DARK_THRESHOLD` below `LIGHT_THRESHOLD`; the LED switches on below the first value and off above the second.

The example uses 350 and 450 as starting values; actual readings depend on the LDR and room lighting. No Wi-Fi connection or additional library is required, including when using the UNO R4 WiFi.

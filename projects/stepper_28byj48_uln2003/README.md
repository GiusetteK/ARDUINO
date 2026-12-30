# 28BYJ-48 stepper motor test

This Arduino UNO/Elegoo UNO project controls a 5 V 28BYJ-48 stepper motor with its ULN2003 driver board. It includes a basic motor test and an optional joystick-controlled sketch.

## Components

- 1 × Arduino UNO, Elegoo UNO, or Arduino UNO R4 WiFi
- 1 × 5 V 28BYJ-48 stepper motor with ULN2003 driver board
- 1 × analog joystick module (for the joystick-control sketch)
- Jumper wires
- USB cable to program and power the Arduino
- 5 V supply for the motor/driver if the Arduino's 5 V source is insufficient

## Wiring

| ULN2003 connection | Arduino / supply |
|---|---|
| IN1 | D8 |
| IN2 | D9 |
| IN3 | D10 |
| IN4 | D11 |
| VCC | 5V |
| GND | GND |
| Motor connector | Plug the 28BYJ-48 cable into the ULN2003 board |

For the joystick-control sketch, also connect:

| Joystick pin | Arduino connection |
|---|---|
| VCC | 5V |
| GND | GND |
| VRx | A0 |
| VRy | A1 |

The motor must connect to the ULN2003 driver, never directly to Arduino pins. If you power the driver from a separate 5 V supply, connect that supply's GND to Arduino GND as well. Do not connect an external 5 V supply to the Arduino 5V pin. Disconnect power before changing wiring.

## Basic motor test

1. Open `stepper_28byj48_uln2003.ino` in the Arduino IDE and select the UNO-compatible board and correct port.
2. Upload the sketch. If the IDE reports that `Stepper.h` is missing, install the **Stepper** library from Library Manager.
3. The motor should turn one revolution each way, pausing briefly between directions.

The speed is set to 8 RPM and the example uses 2048 full steps per revolution. Actual rotation may be slightly different due to the motor's gearbox.

## Joystick control

1. Wire the joystick as shown above, then open `joystick_control/joystick_control.ino` in the Arduino IDE. Select the UNO-compatible board and correct port.
2. Upload the sketch. Push the joystick left or right to rotate in that direction; return it to the center to stop.
3. Move the joystick up or down to adjust speed between 8 and 15 RPM. Depending on the joystick module, pushing up may increase or decrease the speed.

The X-axis center dead zone uses readings from 400 to 600. If the motor creeps while the joystick is centered or does not respond near the edges, adjust `X_LEFT_THRESHOLD` and `X_RIGHT_THRESHOLD` to match the readings from your joystick. The Y-axis readings map to the motor speed range. If the motor vibrates or stalls at the highest speed, lower `MAX_MOTOR_RPM`. The library keeps the motor energized while stopped, which holds its position; disconnect motor power when finished.

Both sketches use Arduino's built-in `Stepper` library; no additional library is required on supported UNO boards.

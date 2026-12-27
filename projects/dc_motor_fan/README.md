# DC motor and fan control

This Arduino UNO/Elegoo UNO sketch controls a low-voltage, reversible brushed DC motor through an H-bridge motor driver. It demonstrates direction changes, stopping, and several PWM speed levels. The sketch prints the current demonstration to the Serial Monitor. Most brushless DC fans are not designed to reverse direction; use one only if its documentation explicitly supports reversing.

## Components

- 1 × Arduino UNO or Elegoo UNO
- 1 × compatible H-bridge motor driver module (for example, an L298N or L293D module)
- 1 × reversible, low-voltage brushed DC motor compatible with the driver and its power supply
- 1 × motor power supply with the correct voltage and current rating
- Jumper wires
- USB cable to program the board and open the Serial Monitor

## Wiring

| Driver signal | Arduino connection |
|---|---|
| ENABLE / ENA | D5 (PWM) |
| DIRA / IN1 | D3 |
| DIRB / IN2 | D4 |
| Driver GND | Arduino GND |
| Motor output terminals | The two motor terminals |
| Motor supply input | External supply matched to the motor and driver |

Driver terminal labels vary by module. Connect the Arduino pins to the equivalent enable and direction inputs on your driver. If the driver has an enable jumper, remove it when the enable pin must be controlled by D5 for PWM speed control. Some drivers have separate logic-power and motor-power connections; follow the module's documentation.

**Do not connect a motor directly to an Arduino pin or power it from the Arduino 5V pin.** Use the motor driver's output terminals and a suitable external motor supply. Connect the supply ground, driver ground, and Arduino GND together. Disconnect USB and motor power before changing wiring.

## Run

1. Open `dc_motor_fan.ino` in the Arduino IDE and select the UNO board and correct port.
2. Upload the sketch.
3. Open the Serial Monitor at **9600 baud** to see the current demonstration stage.

The sketch alternates direction, demonstrates stopping, then runs at several PWM levels before pausing and repeating. PWM values range from `0` (off) to `255` (full speed). Depending on the motor, driver, and load, a low PWM value may not be enough to start the motor.

## Sketch

The sketch uses the Arduino core only; no additional libraries are required. The pin assignments are defined at the beginning of the file.

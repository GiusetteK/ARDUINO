#include <Stepper.h>

const int STEPS_PER_REVOLUTION = 2048;
const int MOTOR_IN1 = 8;
const int MOTOR_IN2 = 10;
const int MOTOR_IN3 = 9;
const int MOTOR_IN4 = 11;

const int JOYSTICK_X_PIN = A0;
const int JOYSTICK_Y_PIN = A1;
const int X_LEFT_THRESHOLD = 400;
const int X_RIGHT_THRESHOLD = 600;
const int MIN_MOTOR_RPM = 8;
const int MAX_MOTOR_RPM = 15;

Stepper stepperMotor(
  STEPS_PER_REVOLUTION,
  MOTOR_IN1,
  MOTOR_IN2,
  MOTOR_IN3,
  MOTOR_IN4
);

void setup() {
  stepperMotor.setSpeed((MIN_MOTOR_RPM + MAX_MOTOR_RPM) / 2);
}

void loop() {
  const int xValue = analogRead(JOYSTICK_X_PIN);
  const int yValue = analogRead(JOYSTICK_Y_PIN);

  int direction = 0;
  if (xValue < X_LEFT_THRESHOLD) {
    direction = -1;
  } else if (xValue > X_RIGHT_THRESHOLD) {
    direction = 1;
  }

  if (direction == 0) {
    delay(5);
    return;
  }

  const int motorRpm = map(
    yValue,
    0,
    1023,
    MIN_MOTOR_RPM,
    MAX_MOTOR_RPM
  );

  stepperMotor.setSpeed(motorRpm);
  stepperMotor.step(direction);
}

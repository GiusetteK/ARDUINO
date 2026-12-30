#include <Stepper.h>

const int STEPS_PER_REVOLUTION = 2048;
const int MOTOR_IN1 = 8;
const int MOTOR_IN2 = 10;
const int MOTOR_IN3 = 9;
const int MOTOR_IN4 = 11;

Stepper stepperMotor(
  STEPS_PER_REVOLUTION,
  MOTOR_IN1,
  MOTOR_IN2,
  MOTOR_IN3,
  MOTOR_IN4
);

void setup() {
  stepperMotor.setSpeed(8);
}

void loop() {
  stepperMotor.step(STEPS_PER_REVOLUTION);
  delay(1000);

  stepperMotor.step(-STEPS_PER_REVOLUTION);
  delay(1000);
}

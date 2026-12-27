const byte X_PIN = A0;
const byte Y_PIN = A1;
const byte SWITCH_PIN = 2;

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  const int xValue = analogRead(X_PIN);
  const int yValue = analogRead(Y_PIN);
  const int switchState = digitalRead(SWITCH_PIN);

  Serial.print("X: ");
  Serial.print(xValue);
  Serial.print(" | Y: ");
  Serial.print(yValue);
  Serial.print(" | Switch: ");
  Serial.println(switchState);

  delay(100);
}

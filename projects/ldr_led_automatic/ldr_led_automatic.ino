const int sensorPin = A0;
const int ledPin = 9;
const int DARK_THRESHOLD = 350;
const int LIGHT_THRESHOLD = 450;

bool ledOn = false;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int lightLevel = analogRead(sensorPin);
  Serial.println(lightLevel);

  if (lightLevel < DARK_THRESHOLD) {
    ledOn = true;
  } else if (lightLevel > LIGHT_THRESHOLD) {
    ledOn = false;
  }

  digitalWrite(ledPin, ledOn ? HIGH : LOW);
  delay(100);
}

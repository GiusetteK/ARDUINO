const int tiltSwitchPin = 2;
const int buzzerPin = 8;
const int ledPin = 9;
const unsigned long BLINK_INTERVAL_MS = 250;

bool alarmTriggered = false;
bool ledOn = false;
int restingState;
unsigned long lastBlinkTime = 0;

void setup() {
  pinMode(tiltSwitchPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  restingState = digitalRead(tiltSwitchPin);
}

void loop() {
  if (!alarmTriggered && digitalRead(tiltSwitchPin) != restingState) {
    alarmTriggered = true;
    tone(buzzerPin, 1500);
  }

  if (alarmTriggered) {
    unsigned long now = millis();
    if (now - lastBlinkTime >= BLINK_INTERVAL_MS) {
      lastBlinkTime = now;
      ledOn = !ledOn;
      digitalWrite(ledPin, ledOn ? HIGH : LOW);
    }
  }
}

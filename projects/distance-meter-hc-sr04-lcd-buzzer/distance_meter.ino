#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const byte TRIG_PIN = 2;
const byte ECHO_PIN = 3;
const byte BUZZER_PIN = 4;
const int BUZZER_THRESHOLD_CM = 50;
const unsigned long BEEP_DURATION_MS = 60;

unsigned long lastBeep = 0;
unsigned long beepStart = 0;
bool buzzerActive = false;

void updateBuzzer(bool validReading, int distanceCm) {
  const unsigned long now = millis();

  if (!validReading || distanceCm > BUZZER_THRESHOLD_CM) {
    noTone(BUZZER_PIN);
    buzzerActive = false;
    return;
  }

  // The intervals become shorter as the object gets closer.
  const int interval = map(
    constrain(distanceCm, 5, BUZZER_THRESHOLD_CM),
    5, BUZZER_THRESHOLD_CM,
    100, 900
  );

  if (buzzerActive && now - beepStart >= BEEP_DURATION_MS) {
    noTone(BUZZER_PIN);
    buzzerActive = false;
  }

  if (!buzzerActive && now - lastBeep >= (unsigned long)interval) {
    tone(BUZZER_PIN, 1500);
    beepStart = now;
    lastBeep = now;
    buzzerActive = true;
  }
}

void showOutOfRange() {
  lcd.setCursor(0, 0);
  lcd.print("No reading      ");
  lcd.setCursor(0, 1);
  lcd.print("Out of range    ");
}

void showDistance(int distanceCm) {
  lcd.setCursor(0, 0);
  lcd.print("Distance:       ");
  lcd.setCursor(10, 0);
  lcd.print(distanceCm);
  lcd.print(" cm ");

  lcd.setCursor(0, 1);
  if (distanceCm < 10) {
    lcd.print("TOO CLOSE       ");
  } else if (distanceCm <= BUZZER_THRESHOLD_CM) {
    lcd.print("Buzzer active   ");
  } else {
    lcd.print("Distance safe   ");
  }
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Meter ready");
  delay(1200);
  lcd.clear();
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    showOutOfRange();
    updateBuzzer(false, 0);
  } else {
    const int distanceCm = (int)(duration * 0.0343 / 2.0);
    showDistance(distanceCm);
    updateBuzzer(true, distanceCm);
  }

  delay(60);
}

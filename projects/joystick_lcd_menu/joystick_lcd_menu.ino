#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const byte X_PIN = A0;
const byte Y_PIN = A1;
const byte SWITCH_PIN = 2;
const unsigned long IDLE_TIMEOUT_MS = 5000;

byte currentPage = 0;
byte displayedPage = 255;
bool idleScreen = false;
bool displayedIdleScreen = false;

int lastButtonReading = HIGH;
int stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long lastActivityTime = 0;
unsigned long lastUpdate = 0;

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  lcd.begin(16, 2);

  lastButtonReading = digitalRead(SWITCH_PIN);
  stableButtonState = lastButtonReading;
  lastActivityTime = millis();
}

void loop() {
  const int xValue = analogRead(X_PIN);
  const int yValue = analogRead(Y_PIN);
  const int buttonReading = digitalRead(SWITCH_PIN);

  const bool stickMoved =
    xValue < 350 || xValue > 650 ||
    yValue < 350 || yValue > 650;

  if (stickMoved) {
    lastActivityTime = millis();
  }

  if (buttonReading != lastButtonReading) {
    lastDebounceTime = millis();
    lastButtonReading = buttonReading;
  }

  if (millis() - lastDebounceTime > 40 &&
      buttonReading != stableButtonState) {
    stableButtonState = buttonReading;

    if (stableButtonState == LOW) {
      currentPage = (currentPage + 1) % 2;
      lastActivityTime = millis();
    }
  }

  idleScreen = millis() - lastActivityTime >= IDLE_TIMEOUT_MS;

  if (idleScreen != displayedIdleScreen ||
      (!idleScreen && currentPage != displayedPage)) {
    lcd.setCursor(0, 0);

    if (idleScreen) {
      lcd.print("Joystick menu   ");
    } else if (currentPage == 0) {
      lcd.print("Joystick values ");
    } else {
      lcd.print("Direction       ");
    }

    displayedPage = currentPage;
    displayedIdleScreen = idleScreen;
    lastUpdate = 0;
  }

  if (millis() - lastUpdate >= 150) {
    lcd.setCursor(0, 1);

    if (idleScreen) {
      lcd.print("Move or press   ");
    } else if (currentPage == 0) {
      lcd.print("X:");
      lcd.print(xValue);
      lcd.print(" Y:");
      lcd.print(yValue);
      lcd.print("   ");
    } else {
      const char* horizontal =
        xValue < 350 ? "LEFT" : xValue > 650 ? "RIGHT" : "CENTER";
      const char* vertical =
        yValue < 350 ? "UP" : yValue > 650 ? "DOWN" : "CENTER";

      lcd.print("X:");
      lcd.print(horizontal);
      lcd.print(" Y:");
      lcd.print(vertical);
      lcd.print("   ");
    }

    lastUpdate = millis();
  }
}

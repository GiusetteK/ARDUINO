#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const byte LED_PINS[] = {5, 6, 13};
const byte BUTTON_PINS[] = {4, 3, 2};
const byte COLOR_COUNT = 3;
const byte MAX_SEQUENCE_LENGTH = 20;
const byte NO_BUTTON = 255;

byte sequence[MAX_SEQUENCE_LENGTH];

byte readPressedButton() {
  for (byte i = 0; i < COLOR_COUNT; i++) {
    if (digitalRead(BUTTON_PINS[i]) == LOW) {
      return i;
    }
  }
  return NO_BUTTON;
}

byte waitForButtonPress() {
  while (true) {
    const byte candidate = readPressedButton();
    if (candidate == NO_BUTTON) {
      continue;
    }

    delay(20);
    if (readPressedButton() != candidate) {
      continue;
    }

    while (readPressedButton() != NO_BUTTON) {
      delay(5);
    }
    delay(30);
    return candidate;
  }
}

void turnOffLeds() {
  for (byte i = 0; i < COLOR_COUNT; i++) {
    digitalWrite(LED_PINS[i], LOW);
  }
}

void flashColor(byte color, unsigned int durationMs) {
  digitalWrite(LED_PINS[color], HIGH);
  delay(durationMs);
  digitalWrite(LED_PINS[color], LOW);
  delay(180);
}

void showSequence(byte length) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Watch sequence");
  lcd.setCursor(0, 1);
  lcd.print("Level ");
  lcd.print(length);
  delay(700);

  for (byte i = 0; i < length; i++) {
    flashColor(sequence[i], 450);
  }
}

void showLevelPrompt(byte level) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Repeat sequence");
  lcd.setCursor(0, 1);
  lcd.print("Level ");
  lcd.print(level);
}

void showGameOver(byte completedLevels) {
  turnOffLeds();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Game over!");
  lcd.setCursor(0, 1);
  lcd.print("Score: ");
  lcd.print(completedLevels);
  lcd.print('/');
  lcd.print(MAX_SEQUENCE_LENGTH);
  delay(1500);
}

void playGame() {
  for (byte level = 1; level <= MAX_SEQUENCE_LENGTH; level++) {
    sequence[level - 1] = random(COLOR_COUNT);
    showSequence(level);
    showLevelPrompt(level);

    for (byte i = 0; i < level; i++) {
      const byte pressedColor = waitForButtonPress();
      flashColor(pressedColor, 150);

      if (pressedColor != sequence[i]) {
        showGameOver(level - 1);
        return;
      }
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Correct!");
    lcd.setCursor(0, 1);
    lcd.print("Next level...");
    delay(800);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("You win!");
  lcd.setCursor(0, 1);
  lcd.print("All 20 levels");
  delay(2000);
}

void setup() {
  for (byte i = 0; i < COLOR_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  turnOffLeds();
  lcd.begin(16, 2);
  randomSeed(analogRead(A0));

  lcd.setCursor(0, 0);
  lcd.print("Simon Says");
  lcd.setCursor(0, 1);
  lcd.print("Press to start");
}

void loop() {
  waitForButtonPress();
  playGame();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Simon Says");
  lcd.setCursor(0, 1);
  lcd.print("Press to restart");
}

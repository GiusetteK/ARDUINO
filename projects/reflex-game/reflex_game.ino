const byte TARGET_COUNT = 3;
const byte TURN_COUNT = 10;
const byte LED_PINS[TARGET_COUNT] = {8, 9, 10};
const byte BUTTON_PINS[TARGET_COUNT] = {2, 3, 4};

int readPressedButton() {
  for (byte i = 0; i < TARGET_COUNT; i++) {
    if (digitalRead(BUTTON_PINS[i]) == LOW) {
      return i;
    }
  }
  return -1;
}

void turnOffLEDs() {
  for (byte i = 0; i < TARGET_COUNT; i++) {
    digitalWrite(LED_PINS[i], LOW);
  }
}

void waitForButtonRelease() {
  while (readPressedButton() != -1) {
    delay(5);
  }
  delay(30);
}

void playGame() {
  byte correctAnswers = 0;
  unsigned long bestTime = 0;
  bool hasBestTime = false;

  Serial.println();
  Serial.println(F("Game started: 10 turns."));
  Serial.println(F("Wait for the LED and press the button with the matching number."));

  for (byte turn = 1; turn <= TURN_COUNT; turn++) {
    bool falseStart;

    do {
      falseStart = false;
      turnOffLEDs();
      waitForButtonRelease();

      Serial.print(F("Turn "));
      Serial.print(turn);
      Serial.println(F(": get ready..."));

      const unsigned long randomWait = random(1500L, 4500L);
      const unsigned long waitStart = millis();

      while (millis() - waitStart < randomWait) {
        if (readPressedButton() != -1) {
          Serial.println(F("False start! Wait for the next signal."));
          falseStart = true;
          break;
        }
        delay(1);
      }

      if (falseStart) {
        continue;
      }

      const byte target = random(TARGET_COUNT);
      digitalWrite(LED_PINS[target], HIGH);
      const unsigned long signalStart = millis();
      int button = -1;

      while (button == -1) {
        const int candidate = readPressedButton();
        if (candidate != -1) {
          delay(20);
          if (readPressedButton() == candidate) {
            button = candidate;
          }
        }
      }

      const unsigned long reactionTime = millis() - signalStart;
      turnOffLEDs();

      if (button == target) {
        correctAnswers++;
        Serial.print(F("Correct! "));
        Serial.print(reactionTime);
        Serial.println(F(" ms"));

        if (!hasBestTime || reactionTime < bestTime) {
          bestTime = reactionTime;
          hasBestTime = true;
        }
      } else {
        Serial.print(F("Wrong button. LED "));
        Serial.print(target + 1);
        Serial.println(F(" was lit."));
      }

      waitForButtonRelease();
    } while (falseStart);
  }

  Serial.println();
  Serial.println(F("Game complete."));
  Serial.print(F("Correct answers: "));
  Serial.print(correctAnswers);
  Serial.print('/');
  Serial.println(TURN_COUNT);

  if (hasBestTime) {
    Serial.print(F("Best time: "));
    Serial.print(bestTime);
    Serial.println(F(" ms"));
  } else {
    Serial.println(F("No correct answers this time."));
  }

  Serial.println(F("Press RESET on the board to play again."));
}

void setup() {
  Serial.begin(9600);

  for (byte i = 0; i < TARGET_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  turnOffLEDs();
  randomSeed(analogRead(A0));
  Serial.println(F("Reflex game ready."));
  delay(1000);
}

void loop() {
  playGame();

  while (true) {
    delay(1000);
  }
}

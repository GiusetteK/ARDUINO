const byte RED_LED = 13;
const byte YELLOW_LED = 12;
const byte BLUE_LED = 11;

const byte RED_BUTTON = 4;
const byte YELLOW_BUTTON = 3;
const byte BLUE_BUTTON = 2;

void turnOffLeds() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
}

bool anyButtonPressed() {
  return digitalRead(RED_BUTTON) == LOW ||
         digitalRead(YELLOW_BUTTON) == LOW ||
         digitalRead(BLUE_BUTTON) == LOW;
}

void waitForButtonRelease() {
  bool messageShown = false;

  while (anyButtonPressed()) {
    if (!messageShown) {
      Serial.println(F("Release all buttons to continue."));
      messageShown = true;
    }
    delay(10);
  }

  delay(30);
}

void setup() {
  Serial.begin(9600);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  pinMode(RED_BUTTON, INPUT_PULLUP);
  pinMode(YELLOW_BUTTON, INPUT_PULLUP);
  pinMode(BLUE_BUTTON, INPUT_PULLUP);

  randomSeed(analogRead(A0));
  turnOffLeds();
  Serial.println(F("Reflex game ready."));
}

void loop() {
  turnOffLeds();
  waitForButtonRelease();

  Serial.println(F("Get ready..."));
  delay(random(1000, 4000));

  const byte target = random(1, 4);

  if (target == 1) {
    digitalWrite(RED_LED, HIGH);
  } else if (target == 2) {
    digitalWrite(YELLOW_LED, HIGH);
  } else {
    digitalWrite(BLUE_LED, HIGH);
  }

  const unsigned long startTime = millis();
  byte pressedButton = 0;

  while (pressedButton == 0) {
    if (digitalRead(RED_BUTTON) == LOW) {
      pressedButton = 1;
    } else if (digitalRead(YELLOW_BUTTON) == LOW) {
      pressedButton = 2;
    } else if (digitalRead(BLUE_BUTTON) == LOW) {
      pressedButton = 3;
    }

    delay(1);
  }

  const unsigned long reactionTime = millis() - startTime;
  turnOffLeds();

  if (pressedButton == target) {
    Serial.print(F("Correct! Time: "));
    Serial.print(reactionTime);
    Serial.println(F(" ms"));
  } else {
    Serial.println(F("Wrong button!"));
  }

  waitForButtonRelease();
  delay(500);
}

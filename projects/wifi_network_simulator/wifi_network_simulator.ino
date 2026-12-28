#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const byte X_PIN = A0;
const byte Y_PIN = A1;
const byte SWITCH_PIN = 2;

const int LEFT_THRESHOLD = 350;
const int RIGHT_THRESHOLD = 650;
const int CENTER_MIN = 400;
const int CENTER_MAX = 600;
const int Y_UP_THRESHOLD = 350;
const unsigned long FAKE_SCAN_DURATION_MS = 3000;

struct DemoNetwork {
  const char* name;
  int rssi;
  byte channel;
};

const DemoNetwork networks[] = {
  {"CasaHI-FI4", -48, 1},
  {"ReteLab", -67, 6},
  {"ROOMNet", -81, 11},
  {"IoT_SNET", -55, 3},
  {"z0neWiFi", -73, 9}
};

const byte NETWORK_COUNT = sizeof(networks) / sizeof(networks[0]);
const byte NETWORKS_SCREEN = 0;
const byte SCAN_SCREEN = 1;

byte currentNetwork = 0;
byte currentScreen = NETWORKS_SCREEN;
bool demoOn = false;
bool xArmed = false;
bool yArmed = false;

int lastButtonReading = HIGH;
int stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long scanStartedAt = 0;
int lastScanPercent = -1;

void clearLine(byte row) {
  lcd.setCursor(0, row);
  lcd.print("                ");
  lcd.setCursor(0, row);
}

bool axisIsCentered(int value) {
  return value >= CENTER_MIN && value <= CENTER_MAX;
}

void showDemoOff() {
  lcd.setCursor(0, 0);
  lcd.print("WiFi DEMO OFF   ");
  lcd.setCursor(0, 1);
  lcd.print("Press to start  ");
}

void showNetwork() {
  clearLine(0);
  lcd.print("DEMO ");
  lcd.print(networks[currentNetwork].name);

  clearLine(1);
  lcd.print(networks[currentNetwork].rssi);
  lcd.print("dBm Ch");
  lcd.print(networks[currentNetwork].channel);
  lcd.print(" ");
  lcd.print(currentNetwork + 1);
  lcd.print('/');
  lcd.print(NETWORK_COUNT);
}

void startFakeScan() {
  currentScreen = SCAN_SCREEN;
  scanStartedAt = millis();
  lastScanPercent = -1;

  clearLine(0);
  lcd.print("SCAN ");
  lcd.print(networks[currentNetwork].name);
  clearLine(1);
  lcd.print("Fake scan 0%");
}

void updateFakeScan() {
  const unsigned long elapsed = millis() - scanStartedAt;

  if (elapsed >= FAKE_SCAN_DURATION_MS) {
    if (lastScanPercent != 100) {
      clearLine(0);
      lcd.print("DEMO SCAN FOUND");
      clearLine(1);
      lcd.print("Ch");
      lcd.print(networks[currentNetwork].channel);
      lcd.print(" RSSI ");
      lcd.print(networks[currentNetwork].rssi);
      lcd.print("dBm");
      lastScanPercent = 100;
    }
    return;
  }

  const int percent =
    (int)(elapsed * 100UL / FAKE_SCAN_DURATION_MS);
  if (percent != lastScanPercent) {
    clearLine(1);
    lcd.print("Fake scan ");
    lcd.print(percent);
    lcd.print('%');
    lastScanPercent = percent;
  }
}

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  lcd.begin(16, 2);

  lastButtonReading = digitalRead(SWITCH_PIN);
  stableButtonState = lastButtonReading;
  showDemoOff();
}

void loop() {
  const int xValue = analogRead(X_PIN);
  const int yValue = analogRead(Y_PIN);
  const int buttonReading = digitalRead(SWITCH_PIN);

  if (buttonReading != lastButtonReading) {
    lastDebounceTime = millis();
    lastButtonReading = buttonReading;
  }

  if (millis() - lastDebounceTime > 40 &&
      buttonReading != stableButtonState) {
    stableButtonState = buttonReading;

    if (stableButtonState == LOW) {
      demoOn = !demoOn;
      xArmed = false;
      yArmed = false;

      if (demoOn) {
        currentScreen = NETWORKS_SCREEN;
        showNetwork();
      } else {
        showDemoOff();
      }
    }
  }

  if (!demoOn) {
    return;
  }

  if (axisIsCentered(xValue)) {
    xArmed = true;
  } else if (xArmed && currentScreen == NETWORKS_SCREEN) {
    if (xValue < LEFT_THRESHOLD) {
      currentNetwork = (currentNetwork + NETWORK_COUNT - 1) % NETWORK_COUNT;
      showNetwork();
      xArmed = false;
    } else if (xValue > RIGHT_THRESHOLD) {
      currentNetwork = (currentNetwork + 1) % NETWORK_COUNT;
      showNetwork();
      xArmed = false;
    }
  }

  if (axisIsCentered(yValue)) {
    yArmed = true;
  } else if (yArmed && yValue < Y_UP_THRESHOLD) {
    if (currentScreen == NETWORKS_SCREEN) {
      startFakeScan();
    } else {
      currentScreen = NETWORKS_SCREEN;
      showNetwork();
    }
    yArmed = false;
  }

  if (currentScreen == SCAN_SCREEN) {
    updateFakeScan();
  }
}

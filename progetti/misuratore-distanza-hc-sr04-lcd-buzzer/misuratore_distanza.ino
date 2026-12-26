#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const byte PIN_TRIG = 2;
const byte PIN_ECHO = 3;
const byte PIN_BUZZER = 4;
const int SOGLIA_BUZZER_CM = 50;
const unsigned long DURATA_BEEP_MS = 60;

unsigned long ultimoBeep = 0;
unsigned long inizioBeep = 0;
bool buzzerAttivo = false;

void aggiornaBuzzer(bool misuraValida, int distanzaCm) {
  const unsigned long adesso = millis();

  if (!misuraValida || distanzaCm > SOGLIA_BUZZER_CM) {
    noTone(PIN_BUZZER);
    buzzerAttivo = false;
    return;
  }

  // Gli intervalli si accorciano avvicinandosi all'oggetto.
  const int intervallo = map(
    constrain(distanzaCm, 5, SOGLIA_BUZZER_CM),
    5, SOGLIA_BUZZER_CM,
    100, 900
  );

  if (buzzerAttivo && adesso - inizioBeep >= DURATA_BEEP_MS) {
    noTone(PIN_BUZZER);
    buzzerAttivo = false;
  }

  if (!buzzerAttivo && adesso - ultimoBeep >= (unsigned long)intervallo) {
    tone(PIN_BUZZER, 1500);
    inizioBeep = adesso;
    ultimoBeep = adesso;
    buzzerAttivo = true;
  }
}

void mostraFuoriPortata() {
  lcd.setCursor(0, 0);
  lcd.print("Nessuna misura  ");
  lcd.setCursor(0, 1);
  lcd.print("Fuori portata   ");
}

void mostraDistanza(int distanzaCm) {
  lcd.setCursor(0, 0);
  lcd.print("Distanza:       ");
  lcd.setCursor(10, 0);
  lcd.print(distanzaCm);
  lcd.print(" cm ");

  lcd.setCursor(0, 1);
  if (distanzaCm < 10) {
    lcd.print("TROPPO VICINO   ");
  } else if (distanzaCm <= SOGLIA_BUZZER_CM) {
    lcd.print("Buzzer attivo   ");
  } else {
    lcd.print("Distanza sicura ");
  }
}

void setup() {
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Misuratore pronto");
  delay(1200);
  lcd.clear();
}

void loop() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  const unsigned long durata = pulseIn(PIN_ECHO, HIGH, 30000UL);

  if (durata == 0) {
    mostraFuoriPortata();
    aggiornaBuzzer(false, 0);
  } else {
    const int distanzaCm = (int)(durata * 0.0343 / 2.0);
    mostraDistanza(distanzaCm);
    aggiornaBuzzer(true, distanzaCm);
  }

  delay(60);
}

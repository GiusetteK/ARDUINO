const byte NUMERO_TARGET = 3;
const byte NUMERO_TURNI = 10;
const byte PIN_LED[NUMERO_TARGET] = {8, 9, 10};
const byte PIN_PULSANTE[NUMERO_TARGET] = {2, 3, 4};

int leggiPulsantePremuto() {
  for (byte i = 0; i < NUMERO_TARGET; i++) {
    if (digitalRead(PIN_PULSANTE[i]) == LOW) {
      return i;
    }
  }
  return -1;
}

void spegniLED() {
  for (byte i = 0; i < NUMERO_TARGET; i++) {
    digitalWrite(PIN_LED[i], LOW);
  }
}

void attendiRilascioPulsanti() {
  while (leggiPulsantePremuto() != -1) {
    delay(5);
  }
  delay(30);
}

void giocaPartita() {
  byte risposteCorrette = 0;
  unsigned long migliorTempo = 0;
  bool esisteMigliorTempo = false;

  Serial.println();
  Serial.println(F("Partita iniziata: 10 turni."));
  Serial.println(F("Aspetta il LED e premi il pulsante con lo stesso numero."));

  for (byte turno = 1; turno <= NUMERO_TURNI; turno++) {
    bool partenzaAnticipata;

    do {
      partenzaAnticipata = false;
      spegniLED();
      attendiRilascioPulsanti();

      Serial.print(F("Turno "));
      Serial.print(turno);
      Serial.println(F(": preparati..."));

      const unsigned long attesaCasuale = random(1500L, 4500L);
      const unsigned long inizioAttesa = millis();

      while (millis() - inizioAttesa < attesaCasuale) {
        if (leggiPulsantePremuto() != -1) {
          Serial.println(F("Partenza anticipata! Aspetta il prossimo segnale."));
          partenzaAnticipata = true;
          break;
        }
        delay(1);
      }

      if (partenzaAnticipata) {
        continue;
      }

      const byte target = random(NUMERO_TARGET);
      digitalWrite(PIN_LED[target], HIGH);
      const unsigned long inizioSegnale = millis();
      int pulsante = -1;

      while (pulsante == -1) {
        const int candidato = leggiPulsantePremuto();
        if (candidato != -1) {
          delay(20);
          if (leggiPulsantePremuto() == candidato) {
            pulsante = candidato;
          }
        }
      }

      const unsigned long tempoReazione = millis() - inizioSegnale;
      spegniLED();

      if (pulsante == target) {
        risposteCorrette++;
        Serial.print(F("Corretto! "));
        Serial.print(tempoReazione);
        Serial.println(F(" ms"));

        if (!esisteMigliorTempo || tempoReazione < migliorTempo) {
          migliorTempo = tempoReazione;
          esisteMigliorTempo = true;
        }
      } else {
        Serial.print(F("Pulsante sbagliato. Si era acceso il LED "));
        Serial.println(target + 1);
      }

      attendiRilascioPulsanti();
    } while (partenzaAnticipata);
  }

  Serial.println();
  Serial.println(F("Partita terminata."));
  Serial.print(F("Risposte corrette: "));
  Serial.print(risposteCorrette);
  Serial.print('/');
  Serial.println(NUMERO_TURNI);

  if (esisteMigliorTempo) {
    Serial.print(F("Miglior tempo: "));
    Serial.print(migliorTempo);
    Serial.println(F(" ms"));
  } else {
    Serial.println(F("Nessuna risposta corretta questa volta."));
  }

  Serial.println(F("Premi RESET sulla scheda per giocare ancora."));
}

void setup() {
  Serial.begin(9600);

  for (byte i = 0; i < NUMERO_TARGET; i++) {
    pinMode(PIN_LED[i], OUTPUT);
    pinMode(PIN_PULSANTE[i], INPUT_PULLUP);
  }

  spegniLED();
  randomSeed(analogRead(A0));
  Serial.println(F("Gioco dei riflessi pronto."));
  delay(1000);
}

void loop() {
  giocaPartita();

  while (true) {
    delay(1000);
  }
}

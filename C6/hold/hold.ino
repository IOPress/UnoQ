unsigned long tick_ms(unsigned long offset) {
  return millis() + offset;
}

void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D4, INPUT_PULLUP);
}

void loop() {
  while (digitalRead(D4) == 1) {};
  int t = tick_ms(2000);
  delay(10);
  while (digitalRead(D4) == 0) {};
  if (tick_ms(0) < t) {
    digitalWrite(D2, 1);
    delay(1000);
    digitalWrite(D2, 0);
  } else {
    for (int i = 0; i < 10; i++) {
      digitalWrite(D2, 1);
      delay(1000);
      digitalWrite(D2, 0);
      delay(1000);
    }
  }
}

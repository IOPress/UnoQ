void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D4, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(D4)) {
    digitalWrite(D2, 1);
  } else {
    digitalWrite(D2, 0);
    delay(500);
  }
}

void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D4, INPUT_PULLUP);
}

void loop() {
  while (digitalRead(D4) == 1) {};
  delay(10);
  while (digitalRead(D4) == 0) {};
  digitalWrite(D2, 1);
  delay(1000);
  digitalWrite(D2, 0);
}

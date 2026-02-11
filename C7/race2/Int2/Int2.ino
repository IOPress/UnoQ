void ISR(void) {
  digitalWrite(D2, !digitalRead(D2));
}
void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D3, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(D3), ISR, CHANGE);
  pinMode(D5, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(D5), ISR, CHANGE);
}
void loop() {}

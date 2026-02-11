void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D2, INPUT_PULLUP);
}
void loop() {
  digitalWrite(D2, HIGH);
  delayMicroseconds(1);
  digitalWrite(D2, LOW);
  delayMicroseconds(1);
}

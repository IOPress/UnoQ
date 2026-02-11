void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D4, OUTPUT);
}

void loop() {
  digitalWrite(D2, HIGH);
  digitalWrite(D4, LOW);
  digitalWrite(D2, LOW);
  digitalWrite(D4, HIGH);
}

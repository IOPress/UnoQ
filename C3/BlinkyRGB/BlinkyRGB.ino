void setup() {
  pinMode(LED3_G, OUTPUT);
  pinMode(LED4_B, OUTPUT);
}

void loop() {
  digitalWrite(LED3_G, HIGH);
  digitalWrite(LED4_B, LOW);
  delay(1000);
  digitalWrite(LED3_G, LOW);
  digitalWrite(LED4_B, HIGH);
  delay(1000);
}

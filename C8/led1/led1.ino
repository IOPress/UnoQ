void setup() {
}

void loop() {
  for (int d = 0; d < 256; d++) {
    analogWrite(D3, d);
    delay(10);
  }
}



void setup() {
  analogWriteResolution(8);
}

void loop() {
  while (true) {
    for (uint16_t i = 0; i < 255; i++) {
      analogWrite(DAC0, i);
    }
  }
}
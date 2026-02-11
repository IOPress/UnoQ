uint16_t wave[256];
void setup() {
  analogWriteResolution(12);
  for (int i = 0; i < 256; i++) {
    wave[i] = (uint16_t)((2048+ sinf((float)i * 2.0 * 3.14159 / 255.0) * 2048));
  }
}

void loop() {
  while (true) {
    for (uint16_t i = 0; i < 255; i++) {
      analogWrite(DAC0, wave[i]);
    }
  }
}
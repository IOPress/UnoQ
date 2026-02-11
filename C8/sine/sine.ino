void delayMicros(int t){
  t=micros()+t-1;
  while(micros()<t){};
  return;
}
uint8_t wave[256];
void setup() {
  for (int i = 0; i < 256; i++) {
    wave[i] = (uint8_t)((128.0 + sinf((float)i * 2.0 *3.14159 / 255.0) * 128.0));
  }
}

void loop() {
  for (int i = 0; i < 256; i++) {
    analogWrite(D3, wave[i]);
    delayMicros(1000);
  }
}

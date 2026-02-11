void delayMicros(int t){
  t=micros()+t-1;
  while(micros()<t){};
  return;
}

void setup() {
  pinMode(D2, OUTPUT);
}
void loop() {
  digitalWrite(D2, HIGH);
  delayMicros(10);
  digitalWrite(D2, LOW);
  delayMicros(10);
}

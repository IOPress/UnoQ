void ISR(void){
 digitalWrite(D2, !digitalRead(D2));
}
void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D4, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(D4), ISR, CHANGE);
}

void loop() {}

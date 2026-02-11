void setup() {
  pinMode(D2, OUTPUT);
}
volatile int waste=0;
void loop() {
  digitalWrite(D2, HIGH);
  waste=0;waste=0;waste=0;waste=0;
  digitalWrite(D2, LOW);
}

void setup() {
  pinMode(D2, OUTPUT);
}
volatile int i = 0;
int n;
void loop() {
  for (n = 1; n < 11; n++) {
    digitalWrite(D2, HIGH);
    for (i = 0; i < n; i++) {}
    digitalWrite(D2, LOW);
    for (i = 0; i < n; i++) {}
  }
}

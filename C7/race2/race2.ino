#include <Arduino_RouterBridge.h>

volatile char data[3];
void ISR(void) {
  for (int i = 0; i < 3; i++) data[i] = 'A';
  digitalWrite(D2, !digitalRead(D2));
}
void setup() {
  Monitor.begin();
  pinMode(D4, INPUT);
  pinMode(D2, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(D4), ISR, CHANGE);
}
void loop() {
  while (true) {
    detachInterrupt(digitalPinToInterrupt(D4));
    for (int i = 0; i < 3; i++) data[i] = 'B';
    if (data[0] != data[1] || data[1] != data[2] || data[2] != data[0]) {
      Monitor.print(data[0]);
      Monitor.print(data[1]);
      Monitor.println(data[2]);
      break;
    }
    attachInterrupt(digitalPinToInterrupt(D4), ISR, CHANGE);
  }
}

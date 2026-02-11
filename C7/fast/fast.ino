#include <Arduino_RouterBridge.h>
volatile unsigned long t = 0;
volatile int state = 0;

unsigned long tick_us(unsigned long offset) {
  return micros() + offset;
}

void ISR(void) {
  t = tick_us(-t);
  state++;
  digitalWrite(D2, !digitalRead(D2));
}
void setup() {
  Monitor.begin();
  pinMode(D2, OUTPUT);
  pinMode(D4, INPUT);  
}
void loop() {
  attachInterrupt(digitalPinToInterrupt(D4), ISR, CHANGE);
  while (state < 2) {};
  detachInterrupt(digitalPinToInterrupt(D4));
  Monitor.print(t);
  Monitor.print("   ");
  Monitor.println(state);
  state = 0;
  t = 0;
  delay(1000);
}

#include <Arduino_RouterBridge.h>
void setup() {
  Monitor.begin();
}


void loop() {
  int16_t data;
  unsigned long s = micros();
  for (int i = 0; i < 100000; i++) {
    data = analogRead(A0);
    
  }
  s = micros() - s;
  Monitor.println(s);
}
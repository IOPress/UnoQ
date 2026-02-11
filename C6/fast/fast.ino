#include <Arduino_RouterBridge.h>
unsigned long tick_us(unsigned long offset) {
  return micros() + offset;
}
void setup() {
  pinMode(D4, INPUT);
  Monitor.begin();
}
void loop() {
  
  while (digitalRead(D4) == 1) {};
  while (digitalRead(D4) == 0) {};
  int t = tick_us(0);
  while (digitalRead(D4) == 1) {};
  t = tick_us(0) - t;
  Monitor.println(t);
  delay(1000);
} 

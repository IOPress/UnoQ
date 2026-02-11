#include <Arduino_RouterBridge.h>
void setup() {
  Monitor.begin();
}

void loop() {
  analogReadResolution(14);
  uint16_t data = analogRead(A0);
  Monitor.println(data*3.3/16384);
  delay(100);
}

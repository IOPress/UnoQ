#include "Arduino_RouterBridge.h"
void setup() {
  Monitor.begin(9600);
  delay(2000);
  Monitor.println();
  Monitor.println("Hello World");
}

void loop() {
}

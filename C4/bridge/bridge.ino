#include <Arduino_RouterBridge.h>

void setup() {
  pinMode(D2, OUTPUT);
}

void loop() {
  while (true) {
    digitalWrite(D2, HIGH);
    digitalWrite(D2, LOW);
  }
}

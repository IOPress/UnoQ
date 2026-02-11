#include "Wire.h"
#include <Arduino_RouterBridge.h>

void setup() {
  Monitor.begin();
  Wire.begin();
}

void loop() {
  Wire.beginTransmission(0x40);
  Wire.write(0xE7);
  Wire.endTransmission(true);

  Wire.requestFrom(0x40, 1);
  int temp = Wire.read();
  Monitor.print("User Register = ");
  Monitor.println(temp);
  delay(2000);
}

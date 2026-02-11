#include "Wire.h"
#include <Arduino_RouterBridge.h>

void setup() {
  Monitor.begin();
  Wire.begin();
}

void loop() {
  Wire.beginTransmission(0x40);
  Wire.write(0xE3);
  Wire.endTransmission();

  int count;
  count = Wire.requestFrom(0x40, 3);

  int msb = Wire.read();
  int lsb = Wire.read();
  int check = Wire.read();
  Monitor.println(msb);
  Monitor.println(lsb);
  Monitor.println(check);
  delay(2000);
}

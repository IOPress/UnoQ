#include "Wire.h"
#include <Arduino_RouterBridge.h>

void setup() {
  Monitor.begin();
  Wire.begin();
}

void loop() {
  Wire.beginTransmission(0x40);
  Wire.write(0xF3);
  Wire.endTransmission();

  int count;
  int msb;
  int lsb;
  int check;
    do {
    count = Wire.requestFrom(0x40, 3);
    msb = Wire.read();
    lsb = Wire.read();
    check = Wire.read();
    delay(2);
  }  while (count != 3) ;

  Monitor.println(count);
  Monitor.println(msb);
  Monitor.println(lsb);
  Monitor.println(check);
  delay(2000);
}

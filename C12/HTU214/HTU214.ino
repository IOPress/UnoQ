#include "Wire.h"
#include <Arduino_RouterBridge.h>

uint8_t crcCheck(uint8_t msb, uint8_t lsb, uint8_t check) {
  uint32_t data32 = ((uint32_t)msb << 16) | ((uint32_t)lsb << 8) | (uint32_t)check;
  uint32_t divisor = 0x988000;
  for (int i = 0; i < 16; i++) {
    if (data32 & (uint32_t)1 << (23 - i)) data32 ^= divisor;
    divisor >>= 1;
  };
  return (uint8_t)data32;
}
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
  } while (count != 3);
  Monitor.println(msb);
  Monitor.println(lsb);
  Monitor.println(check);

  unsigned int data16 = ((unsigned int)msb << 8) | (unsigned int)(lsb & 0xFC);
  float temp = (float)(-46.85 + (175.72 * data16 / (float)65536));
  Monitor.print("Temperature =");
  Monitor.println(temp);

  Wire.beginTransmission(0x40);
  Wire.write(0xF5);
  Wire.endTransmission(false);

  do {

    count = Wire.requestFrom(0x40, 3);
    msb = Wire.read();
    lsb = Wire.read();
    check = Wire.read();
    delay(2);
  } while (count == 0);

  data16 = ((unsigned int)msb << 8) | (unsigned int)(lsb & 0xFC);
  float hum = -6 + (125.0 * (float)data16) / 65536;
  Monitor.print("Humidity =");
  Monitor.println(hum);
  Monitor.print("crc = ");
  Monitor.println(crcCheck(msb, lsb, check));

  delay(2000);
}

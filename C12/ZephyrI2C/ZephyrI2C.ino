#include <Arduino_RouterBridge.h>

#define i2cmsb buf[0]
#define i2clsb buf[1]
#define i2ccheck buf[2]

static const struct device *i2c = DEVICE_DT_GET(DT_NODELABEL(i2c2));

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
}

void loop() {
  if (!device_is_ready(i2c)) {
        Monitor.println("Device SPI not ready");
        return;
  }
  uint8_t buf[3];
  buf[0] = 0xE3;
  i2c_write(i2c, buf, 1, 0x40);
  i2c_read(i2c, buf, 3, 0x40);
  unsigned int data16 = ((unsigned int)i2cmsb << 8) | (unsigned int)(i2clsb & 0xFC);
  float temp = (float)(-46.85 + (175.72 * data16 / (float)65536));
  Monitor.print("Temperature =");
  Monitor.println(temp);
  Monitor.print("crc = ");
  Monitor.println(crcCheck(i2cmsb, i2clsb, i2ccheck));
  buf[0] = 0xE5;
  i2c_write(i2c, buf, 1, 0x40);
  i2c_read(i2c, buf, 3, 0x40);

  data16 = ((unsigned int)i2cmsb << 8) | (unsigned int)(i2clsb & 0xFC);
  float hum = -6 + (125.0 * (float)data16) / 65536;
  Monitor.print("Humidity =");
  Monitor.println(hum);
  Monitor.print("crc = ");
  Monitor.println(crcCheck(i2cmsb, i2clsb, i2ccheck));

  delay(2000);
}

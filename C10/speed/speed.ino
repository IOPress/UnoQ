#include <SPI.h>
#include <Arduino_RouterBridge.h>


float readADC(uint8_t chan) {
  char data[3];
  data[0] = 0x01;
  data[1] = (0x08 | chan) << 4;
  data[2] = 0x00;
  digitalWrite(10, 0);
  SPI.transfer(data, 3);
  digitalWrite(10, 1);
  int raw = (data[1] & 0x03) << 8 | data[2];
  float volts = raw * 3.3 / 1023.0;
  return volts;
}


void setup() {
  pinMode(10, OUTPUT);
  digitalWrite(10, 1);
  SPI.begin();
  SPI.beginTransaction(SPISettings(1000, MSBFIRST, SPI_MODE0));
  Monitor.begin(9600);
}

char data[3];
void loop() {
  while (true) {
    float volts = readADC(0);
  }
}

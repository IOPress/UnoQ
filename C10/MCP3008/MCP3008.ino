#include <SPI.h>
#include <Arduino_RouterBridge.h>
void setup() {
  pinMode(10, OUTPUT);
  digitalWrite(10, 1);
  SPI.begin();
  SPI.beginTransaction(SPISettings(625000U, MSBFIRST, SPI_MODE0));
  Monitor.begin(9600);
}

char data[3];
void loop() {
  data[0] = 0x01;
  data[1] = 0x80;
  data[2] = 0x00;
  digitalWrite(10, 0);
  SPI.transfer(data,3);
  digitalWrite(10, 1);
  int raw =  (data[1] & 0x03) << 8 |data[2];
  Monitor.println(raw);
  float volts=raw*3.3/1023.0;
  Monitor.println(volts);
  delay(1000);
}

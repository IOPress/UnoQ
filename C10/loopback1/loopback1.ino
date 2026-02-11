#include <SPI.h>
#include <Arduino_RouterBridge.h>
void setup() {
  pinMode(10, OUTPUT);
  digitalWrite(10, 1);
  SPI.begin();
  SPI.beginTransaction(SPISettings(625000U, MSBFIRST, SPI_MODE0));
  Monitor.begin();
}

void loop() {
  digitalWrite(10, 0);
  char receivedVal = SPI.transfer(0xAA);
  digitalWrite(10, 1);
  Monitor.println(receivedVal,HEX);
  delay(1000);
}
#include <Arduino_RouterBridge.h>


void setup() {
  Monitor.begin();
}

void loop() {
  pinMode(D2, OUTPUT);
  digitalWrite(D2, 1);
  delay(1000);
  digitalWrite(D2, 0);
  delay(2);
  pinMode(D2, INPUT);
  while (digitalRead(D2) == 1) {};
  while (digitalRead(D2) == 0) {};
  while (digitalRead(D2) == 1) {};

  int64_t t2;
  uint32_t data = 0;
  int64_t t1 = micros();
  for (int i = 0; i < 32; i++) {
    while (digitalRead(D2) == 0) {
    };
    while (digitalRead(D2) == 1) {
    };
    t2 = micros();
    data = data << 1;
    data = data | ((t2 - t1) > 100);
    t1 = t2;
  }

  uint8_t checksum = 0;
  for (int i = 0; i < 8; i++) {
    while (digitalRead(D2) == 0) {};
    while (digitalRead(D2) == 1) {};
    t2 = micros();
    checksum = checksum << 1;
    checksum = checksum | ((t2 - t1) > 100);
    t1 = t2;
  }


  Monitor.println(data);
  uint8_t byte1 = (data >> 24 & 0xFF);
  uint8_t byte2 = (data >> 16 & 0xFF);
  uint8_t byte3 = (data >> 8 & 0xFF);
  uint8_t byte4 = (data & 0xFF);
  Monitor.println(checksum);
  Monitor.println((byte1 + byte2 + byte3 + byte4) & 0xFF);
  float humidity = (float)((byte1 << 8) | byte2) / 10.0;
  Monitor.println(humidity);
  float temperature;
  int neg = byte3 & 0x80;
  byte3 = byte3 & 0x7F;
  temperature = (float)(byte3 << 8 | byte4) / 10.0;
  if (neg > 0)
    temperature = -temperature;
  Monitor.println(temperature);
  delay(3000);
}

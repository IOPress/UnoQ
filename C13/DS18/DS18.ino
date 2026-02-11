#include <Arduino_RouterBridge.h>

void delayMicros(int t) {
  t = micros() + t - 1;
  while (micros() < t) {};
  return;
}

uint8_t readBit(uint8_t pin) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, 0);
  delayMicros(2);
  digitalWrite(pin, 1);
  pinMode(pin, INPUT);
  delayMicros(5);
  uint8_t b = digitalRead(pin);
  delayMicros(60);
  return b;
}

void writeBit(uint8_t pin, int b) {
  int delay1, delay2;
  if (b == 1) {
    delay1 = 6;
    delay2 = 64;
  } else {
    delay1 = 60;
    delay2 = 10;
  }
  pinMode(pin, OUTPUT);
  digitalWrite(pin, 0);
  delayMicros(delay1);
  digitalWrite(pin, 1);
  delayMicros(delay2);
  pinMode(pin, INPUT);
}

int readByte(uint8_t pin) {
  int byte = 0;
  for (int i = 0; i < 8; i++) {
    byte = byte | readBit(pin) << i;
  };
  return byte;
}

void writeByte(uint8_t pin, int byte) {
  for (int i = 0; i < 8; i++) {
    if (byte & 1) {
      writeBit(pin, 1);
    } else {
      writeBit(pin, 0);
    }
    byte = byte >> 1;
  }
}

int convert(uint8_t pin) {
  writeByte(pin, 0x44);
  int i;
  for (i = 0; i < 500; i++) {
    delayMicros(100000);
    if (readBit(pin) == 1)
      break;
  }
  return i;
}

uint8_t crc8(uint8_t* data, uint8_t len) {
  uint8_t temp;
  uint8_t databyte;
  uint8_t crc = 0;
  for (int i = 0; i < len; i++) {
    databyte = data[i];
    for (int j = 0; j < 8; j++) {
      temp = (crc ^ databyte) & 0x01;
      crc >>= 1;
      if (temp)
        crc ^= 0x8C;
      databyte >>= 1;
    }
  }
  return crc;
}

int presence(int pin) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, 1);
  delayMicros(1000);
  digitalWrite(pin, 0);
  delayMicros(480);
  digitalWrite(pin, 1);
  delayMicros(70);
  pinMode(pin, INPUT);
  int res = digitalRead(pin);
  delayMicros(410);
  return res;
}

float getTemperature(uint8_t pin) {
  if (presence(pin) == 1) return -1000;
  writeByte(pin, 0xCC);
  if (convert(pin) == 500) return -3000;
  presence(pin);
  writeByte(pin, 0xCC);
  writeByte(pin, 0xBE);
  uint8_t data[9];
  for (int i = 0; i < 9; i++) {
    data[i] = readByte(pin);
  }
  uint8_t crc = crc8(data, 9);
  // if (crc != 0) return -2000;
  int t1 = data[0];
  int t2 = data[1];
  int16_t temp1 = (t2 << 8 | t1);
  float temp = (float)temp1 / 16;
  return temp;
}

void setup() {
  Monitor.begin();
}

void loop() {
  float temp = getTemperature(D2);
  Monitor.println(temp);

  delay(3000);
}

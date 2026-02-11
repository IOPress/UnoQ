#include <Arduino_RouterBridge.h>

unsigned long tick_us(unsigned long offset) {
  return micros() + offset;
}
void delay_until(unsigned long t) {
  do {
  } while (t > micros());
}

unsigned long t;
int edge;
int buttonNow, buttonState;
int s = 0;

void setup() {
  pinMode(4, INPUT_PULLUP);
  buttonState = digitalRead(4);
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);
  digitalWrite(D1, 1);
  digitalWrite(D2, 0);
  digitalWrite(D3, 0);
  Serial.begin(9600);
}

void loop() {
  buttonNow = digitalRead(D4);
  t = tick_us(0);
  edge = buttonNow-buttonState;
  buttonState = buttonNow;
  switch (s) {
    case 0:
      if (edge == 1) {
        s = 1;
        digitalWrite(D1, 0);
        digitalWrite(D2, 1);
        digitalWrite(D3, 0);
      }
      break;
    case 1:
      if (edge == 1) {
        s = 2;
        digitalWrite(D1, 0);
        digitalWrite(D2, 0);
        digitalWrite(D3, 1);
      }
      break;
    case 2:
      if (edge == 1) {
        s = 0;
        digitalWrite(D1, 1);
        digitalWrite(D2, 0);
        digitalWrite(D3, 0);
      }
      break;
    default:
      s = 0;
  }
  delay_until(t + 100 * 1000);
}


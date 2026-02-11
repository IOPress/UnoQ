#include <Arduino_RouterBridge.h>

unsigned long tick_us(unsigned long offset) {
  return micros() + offset;
}
void delay_until(unsigned long t) {
  do {
  } while (t > micros());
}

void setup() {
  pinMode(D4, INPUT_PULLUP);
  Monitor.begin();
}

unsigned long t;
int s = 0;
int i;
int count = 0;
void loop() {
  i = digitalRead(D4);
  t = tick_us(100 * 1000);
  switch (s) {
    case 0:  //button not pushed
      if (!i) {
        s = 1;
        count++;
        Monitor.print("Button Push ");
        Monitor.println(count);
      }
      break;
    case 1:  //Button pushed
      if (i) {
        s = 0;
      }
      break;
    default:
      s = 0;
  }
  delay_until(t);
}

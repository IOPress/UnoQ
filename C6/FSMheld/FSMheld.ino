#include <Arduino_RouterBridge.h>

unsigned long tick_us(unsigned long offset) {
  return micros() + offset;
}
void delay_until(unsigned long t) {
  do {
  } while (t > micros());
}
void setup() {
  pinMode(4, INPUT_PULLUP);
  Monitor.begin();
}
unsigned long t, tpush, twait;
int s = 0;
int i;
void loop() {
  i = digitalRead(D4);
  t = tick_us(0);
  switch (s) {
    case 0:  //button not pushed
      if (!i) {
        s = 1;
        tpush = t;
      }
      break;
    case 1:  //Button pushed
      if (i) {
        s = 0;
        if ((t - tpush) > 2000000) {
          Monitor.println("Button held");
        } else {
          Monitor.println("Button pushed");
        }
      }
      break;
    default:
      s = 0;
  }
  delay_until(t + 100 * 1000);
}

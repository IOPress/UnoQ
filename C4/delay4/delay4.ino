unsigned long tick_us(unsigned long offset) {
  return micros() + offset;
}

void delay_until(unsigned long t) {
  do {
  } while (t > micros());
}

void setup() {
  pinMode(D2, OUTPUT);
}

volatile int i = 0;
int n = 2;
unsigned long width = 1000;
unsigned long t;

void loop() {
  t = tick_us(width);
  digitalWrite(D2, HIGH);
  for (i = 0; i < n; i++) {}
  delay_until(t);
  t = tick_us(width);
  digitalWrite(D2, LOW);
  for (i = 0; i < n; i++) {}
  delay_until(t);
}

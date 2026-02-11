void setup() {
  pinMode(D2, OUTPUT);
}

void gpio_toggle(int gpio_num) {
  digitalWrite(gpio_num, !digitalRead(gpio_num));
}

void loop() {
  gpio_toggle(D2);
  delay(1000);
  gpio_toggle(D2);
  delay(1000);
}

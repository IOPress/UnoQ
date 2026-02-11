
static const struct device *port = DEVICE_DT_GET(DT_NODELABEL(gpiob));
void setup() {
  pinMode(D2, OUTPUT);
}

void loop() {
  gpio_pin_set_raw(port, 3, 1);
  gpio_pin_set_raw(port, 3, 0);  
}

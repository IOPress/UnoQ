static const struct device *port = DEVICE_DT_GET(DT_NODELABEL(gpiof));
void setup() {
  for (int pin = 0; pin < 11; pin++) {
    gpio_pin_configure(port, pin, GPIO_INPUT);
  };
  gpio_pin_configure(port, 0, GPIO_OUTPUT_HIGH);
  gpio_pin_configure(port, 1, GPIO_OUTPUT_LOW);
}

void loop() {
}


static const struct device *port = DEVICE_DT_GET(DT_NODELABEL(gpiob));
int32_t mask = 1 << 0 | 1 << 3;
int32_t value1 = 0 << 0 | 1 << 3;
int32_t value2 = 1 << 0 | 0 << 3;

void setup() {
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);
}

void loop() {
  gpio_port_set_masked_raw (port,  mask, value1);
  gpio_port_set_masked_raw (port,  mask, value2);
}

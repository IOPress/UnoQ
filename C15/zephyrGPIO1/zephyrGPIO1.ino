
//static const struct device *port = DEVICE_DT_GET(DT_NODELABEL(gpiob));

static const struct device *port = DEVICE_DT_GET(DT_PATH(soc,pin_controller_42020000,gpio_42020400));
uint8_t regs[]=DT_PROP(DT_PATH(soc,pin_controller_42020000,gpio_42020400), reg);

void setup() {
  pinMode(D2, OUTPUT);
}

void loop() {
  gpio_pin_set_raw(port, 3, 1);
  gpio_pin_set_raw(port, 3, 0);
  //	gpio_port_set_masked_raw (*port,  mask, value);
}

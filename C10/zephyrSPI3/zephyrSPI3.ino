
#include <Arduino_RouterBridge.h>
#include <zephyr/drivers/spi.h>

static const struct device *spi = DEVICE_DT_GET(DT_NODELABEL(spi2));
static const struct device *port = DEVICE_DT_GET(DT_NODELABEL(gpiob));
struct spi_config config;
struct spi_cs_control cs_ctrl = (struct spi_cs_control){
  .gpio = { .port = port, .pin = 9 },
  .delay = 0u,
};


float readADC(uint8_t chan) {
  char dataout[3];
  dataout[0] = 0x01;
  dataout[1] = (0x08 | chan) << 4;
  dataout[2] = 0x00;
  char datain[3];
  struct spi_buf tx_buf[1] = { dataout, 3 };
  struct spi_buf rx_buf[1] = { datain, 3 };
  struct spi_buf_set tx_set = { .buffers = tx_buf, .count = 1 };
  struct spi_buf_set rx_set = { .buffers = rx_buf, .count = 1 };

  int ret = spi_transceive(spi, &config, &tx_set, &rx_set);

  int raw = (datain[1] & 0x03) << 8 | datain[2];
  float volts = raw * 3.3 / 1023.0;
  return volts;
}


void setup() {
  Monitor.begin();
  gpio_pin_configure(port, 9, GPIO_OUTPUT | GPIO_ACTIVE_LOW);
  if (!device_is_ready(spi)) {
    Monitor.println("device not ready.\n");
    return;
  }
  config.frequency = 625000U;
  config.operation = SPI_OP_MODE_MASTER | SPI_WORD_SET(8);
  config.slave = 0;
  config.cs = cs_ctrl;
}
void loop() {
  float volts = readADC(0);
  Monitor.println(volts);
  delay(1000);
}

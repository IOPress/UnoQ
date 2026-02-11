
#include <Arduino_RouterBridge.h>
#include <zephyr/drivers/spi.h>

static const struct device *spi = DEVICE_DT_GET(DT_NODELABEL(spi2));
static const struct device *port = DEVICE_DT_GET(DT_NODELABEL(gpiob));
struct spi_config config;
struct spi_cs_control cs_ctrl = (struct spi_cs_control){
  .gpio = { .port = port, .pin = 9 },
  .delay = 0u,
};

void setup() {
  gpio_pin_configure(port, 9, GPIO_OUTPUT | GPIO_ACTIVE_LOW);
  Monitor.begin();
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
  char dataout[3] = { 0xAA, 0xAA, 0xAA };
  char datain[4];

  struct spi_buf tx_buf[1] = { dataout, 3 };
  struct spi_buf rx_buf[1] = { datain, 4 };

  struct spi_buf_set tx_set = { .buffers = tx_buf, .count = 1 };
  struct spi_buf_set rx_set = { .buffers = rx_buf, .count = 1 };

  int ret = spi_transceive(spi, &config, &tx_set, &rx_set);

  Monitor.println(datain[0], HEX);
  Monitor.println(datain[1], HEX);
  Monitor.println(datain[2], HEX);
  Monitor.println(datain[3], HEX);
  delay(1000);
}

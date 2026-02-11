#include <Arduino_RouterBridge.h>
#include <zephyr/drivers/spi.h>

static const struct device *spi = DEVICE_DT_GET(DT_NODELABEL(spi2));

void setup() {
  pinMode(10, OUTPUT);
  digitalWrite(10, 1);
  Monitor.begin();
  if (!device_is_ready(spi)) {
    Monitor.println("device not ready.\n");
    return;
  }
}


void loop() {

  struct spi_cs_control cs_ctrl = (struct spi_cs_control){
    .gpio = { .port = NULL },
    .delay = 0u,
  };

  struct spi_config config;
  config.frequency = 625000U;
  config.operation = SPI_OP_MODE_MASTER | SPI_WORD_SET(8);
  config.slave = 0;
  config.cs = cs_ctrl;

  char dataout[3] = { 0xAA, 0xAA, 0xAA };
  char datain[4];

  struct spi_buf tx_buf[1] = { dataout, 3 };
  struct spi_buf rx_buf[1] = { datain, 4 };

  struct spi_buf_set tx_set = { .buffers = tx_buf, .count = 1 };
  struct spi_buf_set rx_set = { .buffers = rx_buf, .count = 1 };

  digitalWrite(10, 0);
  int ret = spi_transceive(spi, &config, &tx_set, &rx_set);
  digitalWrite(10, 1);
  Monitor.println(datain[0], HEX);
  Monitor.println(datain[1], HEX);
  Monitor.println(datain[2], HEX);
  Monitor.println(datain[3], HEX);
  delay(1000);
}
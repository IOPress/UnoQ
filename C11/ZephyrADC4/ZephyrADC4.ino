#include <Arduino_RouterBridge.h>

#define ADC_DT_SPEC(n, p, i) ADC_DT_SPEC_GET_BY_IDX(n, i),
static const struct adc_dt_spec arduino_adc[] = {
  DT_FOREACH_PROP_ELEM(DT_PATH(zephyr_user), io_channels, ADC_DT_SPEC)
};

void setup() {
  Monitor.begin();
}

void loop() {
  const struct adc_dt_spec adcspec = arduino_adc[0];
  const struct device *adc = adcspec.dev;
  struct adc_channel_cfg chansetup = adcspec.channel_cfg;

  chansetup.channel_id = 9;
  adc_channel_setup(adc, &chansetup);
  chansetup.channel_id = 10;
  adc_channel_setup(adc, &chansetup);

  const struct adc_sequence_options options = {
    .interval_us = 0,
    .extra_samplings = 1,
  };

  uint16_t buf[2][2];
  struct adc_sequence seq = {
    .options = &options,
    .buffer = buf,
    .buffer_size = sizeof(buf),
  };
  seq.channels = BIT(9) | BIT(10);
  seq.resolution = 14;
  seq.oversampling = 0;

  adc_read(adc, &seq);

  Monitor.print(buf[0][0]);
  Monitor.print("  ");
  Monitor.println(buf[0][1]);

  Monitor.print(buf[1][0]);
  Monitor.print("  ");
  Monitor.println(buf[1][1]);
  delay(1000);
}
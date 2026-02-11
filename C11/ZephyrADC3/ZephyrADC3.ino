#include <Arduino_RouterBridge.h>

#define ADC_DT_SPEC(n, p, i) ADC_DT_SPEC_GET_BY_IDX(n, i),
static const struct adc_dt_spec arduino_adc[] = {
  DT_FOREACH_PROP_ELEM(DT_PATH(zephyr_user), io_channels, ADC_DT_SPEC)
};

void setup() {
  Monitor.begin();
}

void loop() {
  const struct adc_dt_spec adc0 = arduino_adc[0];
  const struct adc_dt_spec adc1 = arduino_adc[1];

  adc_channel_setup(adc0.dev, &adc0.channel_cfg);
  adc_channel_setup(adc1.dev, &adc1.channel_cfg);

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
  seq.channels = BIT(adc0.channel_id) | BIT(adc1.channel_id);
  seq.resolution = adc0.resolution;
  seq.oversampling = adc0.oversampling;

  adc_read(adc0.dev, &seq);

  Monitor.print(buf[0][0]);
  Monitor.print("  ");
  Monitor.println(buf[0][1]);

  Monitor.print(buf[1][0]);
  Monitor.print("  ");
  Monitor.println(buf[1][1]);
  delay(1000);
}
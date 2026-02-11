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
    adc_channel_setup(adc0.dev, &adc0.channel_cfg);

  uint16_t buf;
  struct adc_sequence seq = {
    .buffer = &buf,
    .buffer_size = sizeof(buf),
  };
  seq.channels = BIT(adc.channel_id);
  seq.resolution = adc.resolution;
  seq.oversampling = adc.oversampling;

  adc_read(adc.dev, &seq);
  
  Monitor.println(buf);
  delay(1000);
}
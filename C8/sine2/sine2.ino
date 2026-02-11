#define PWM_DT_SPEC(n, p, i) PWM_DT_SPEC_GET_BY_IDX(n, i),

int pwmSet(int IDX, int freq, int duty) {
  const struct pwm_dt_spec arduino_pwm[] = { DT_FOREACH_PROP_ELEM(DT_PATH(zephyr_user), pwms, PWM_DT_SPEC) };
  struct pwm_dt_spec pwm = arduino_pwm[IDX];
  if (!pwm_is_ready_dt(&pwm)) {
    return -1;
  }
  pwm_set(pwm.dev, pwm.channel, PWM_HZ(freq), PWM_HZ((int64_t)freq) * duty / 1000, pwm.flags);
  return 0;
}


uint8_t wave[256];

void setup() {
  for (int i = 0; i < 256; i++) {
    wave[i] = (uint8_t)((50 + sinf((float)i * 2.0 * 3.14159 / 255.0) * 50.0));
  }
}

void loop() {
  while (true) {
    for (int i = 0; i < 256; i++) {
      pwmSet(0, 150000, wave[i] * 10);
      for (volatile int i = 0; i < 35; i++) {}
    }
  }
}

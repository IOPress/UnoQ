#define PWM_DT_SPEC(n, p, i) PWM_DT_SPEC_GET_BY_IDX(n, i),

int pwmSet(int IDX, int freq, int duty) {
  const struct pwm_dt_spec arduino_pwm[] = { DT_FOREACH_PROP_ELEM(DT_PATH(zephyr_user),
                                                                  pwms, PWM_DT_SPEC) };
  struct pwm_dt_spec pwm = arduino_pwm[IDX];
  if (!pwm_is_ready_dt(&pwm)) {
    return -1;
  }
  pwm_set(pwm.dev, pwm.channel, PWM_HZ(freq),
          PWM_HZ((int64_t)freq) * duty / 1000, pwm.flags);
  return 0;
}

void setup() {
}

void loop() {
  pwmSet(0, 50, 25);
  delay(100);
  pwmSet(0, 50, 75);
  delay(100);
  pwmSet(0, 50, 125);
  delay(100);
}

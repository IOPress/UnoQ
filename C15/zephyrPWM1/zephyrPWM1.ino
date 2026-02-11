static const struct device *pwm = DEVICE_DT_GET(DT_PWMS_CTLR_BY_IDX(DT_PATH(zephyr_user), 2));

int pwmSet(int IDX, int freq, int duty) {
  if (!device_is_ready(pwm)) {
    return -1;
  }
  pwm_set(pwm, 4, PWM_HZ(freq), PWM_HZ((int64_t)freq) * duty / 1000, 0);
  return 0;
}

void setup() {
  pwmSet(2, 2000, 100);
}

void loop() {
}

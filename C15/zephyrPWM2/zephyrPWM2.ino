const struct pwm_dt_spec pwm =
             PWM_DT_SPEC_GET_BY_IDX(DT_PATH(zephyr_user), 2);

int pwmSet(int IDX, int freq, int duty) {
   if (!pwm_is_ready_dt(&pwm)) {
     return -1;
   }
  pwm_set(pwm.dev, pwm.channel, PWM_HZ(freq), 
                        PWM_HZ((int64_t)freq) * duty / 1000, 0);
  return 0;
}

void setup() {
  pwmSet(2, 2000, 100);
}

void loop() {
}

#define PWM_DT_SPEC(n, p, i) PWM_DT_SPEC_GET_BY_IDX(n, i),

class Servo {
private:
  int max;
  int min;
  struct pwm_dt_spec pwm;

public:
  Servo(int IDX) {
    const struct pwm_dt_spec arduino_pwm[] = { DT_FOREACH_PROP_ELEM(DT_PATH(zephyr_user),
                                                                    pwms, PWM_DT_SPEC) };
    pwm = arduino_pwm[IDX];
    max = 12.5 * 10;
    min = 2.5 * 10;
  }
  void setAngle(float a) {
    int duty = (float)(max - min) * a + min;
    pwm_set(pwm.dev, pwm.channel, PWM_HZ(50), PWM_HZ((int64_t)50) * duty / 1000,PWM_POLARITY_INVERTED );
  }
};

Servo myServo(0);
void setup() { 
}
void loop() {
  myServo.setAngle(1.0);
  delay(1000);
  myServo.setAngle(0.5);
  delay(1000);
  myServo.setAngle(0.0);
  delay(1000);
}



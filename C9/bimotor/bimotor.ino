class BiMotor {
private:
  int gpio1;
  int gpio2;
  int duty;
  bool forward;
public:
  BiMotor(int pin1, int pin2) {
    gpio1 = pin1;
    gpio2 = pin2;
  }
  void setSpeedDirection(float s, bool f) {
    duty = s * 255;
    forward = f;
    if (forward) {
      analogWrite(gpio2, 0);
      analogWrite(gpio1, duty);
    } else {
      analogWrite(gpio1, 0);
      analogWrite(gpio2, duty);
    }
  }
};

BiMotor *motor1;
void setup() {
  motor1 = new BiMotor(D3, D5);
  motor1->setSpeedDirection(0.5, true);
  delay(100);
  motor1->setSpeedDirection(0.5, false);
}

void loop() {
  // put your main code here, to run repeatedly:
}

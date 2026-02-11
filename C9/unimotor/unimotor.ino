class UniMotor {
private:
  int gpio;
  int duty;
public:
  UniMotor(int pin) {
    gpio = pin;
  }
  void setSpeed(float s) {
    duty = s * 255;
    analogWrite(gpio, duty);
  }
};

UniMotor *motor1;
void setup() {
  motor1 = new UniMotor(D3);
  motor1->setSpeed(0.5);
}

void loop() {
}

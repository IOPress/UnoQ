class Stepperbi {
private:
  int gpio;
  int stepTable[8] = { 2, 0, 1, 2, 3, 1, 0, 3 };
  int state = 0;
public:
  Stepperbi(int pin1) {
    gpio = pin1;
    for (int i = 0; i < 4; i++) {
      pinMode(gpio + i, OUTPUT);
      digitalWrite(gpio + i, 0);
    }
    digitalWrite(gpio, 1);
  }
  void step(int step) {
    if (step > 0) {
      digitalWrite(gpio + stepTable[state], (state + 1) % 2);
      state = (state + 1) % 8;
    } else {
      state = (state +7) % 8;
      digitalWrite(gpio + stepTable[state], state % 2);
    };
  }
};
Stepperbi stepper1=Stepperbi(D0);
void loop() {
  stepper1.step(1);
  delay(10);
}

void setup() {}






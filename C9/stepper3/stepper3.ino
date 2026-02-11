class Stepperbi {
private:
  int gpio;
  int stepTable[4] = { 0,2,1,3 };
  int state = 0;
public:
  Stepperbi(int pin1) {
    gpio = pin1;
    for (int i = 0; i < 8; i++) {
      pinMode(gpio + i, OUTPUT);
      digitalWrite(gpio + i, 0);
    }
    digitalWrite(gpio, 1);
    digitalWrite(gpio+2, 1);
  }
  void step(int step) {
    if (step > 0) {
      digitalWrite(gpio + stepTable[(state+2) % 4],0);
      digitalWrite(gpio + stepTable[state],1);
      state = (state + 1) % 4;
    } else {
      state = (state + 3) % 4;
      digitalWrite(gpio + stepTable[(state+2) % 4],1);
      digitalWrite(gpio + stepTable[state],0);
      
    };
  }
};
Stepperbi stepper1=Stepperbi(D0);
void loop() {
  stepper1.step(1);
  delay(10);
}

void setup() {}






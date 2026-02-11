#include <Stepper.h>

Stepper stepMot1 = Stepper(200, 0, 1, 2, 3);

void setup() {
  stepMot1.setSpeed(1);  
}

void loop() {
    stepMot1.step(100);
}



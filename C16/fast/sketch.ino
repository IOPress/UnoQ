#include "Arduino_RouterBridge.h"
void setup() {
    pinMode(D2, OUTPUT);
    Bridge.begin();
    Bridge.provide("set_led_state", set_led_state);
}

void loop() {
}

void set_led_state(bool state) {
    digitalWrite(D2, state ? LOW : HIGH);
}

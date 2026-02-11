#include "ArduinoGraphics.h"
#include "Arduino_LED_Matrix.h"
#include "Arduino_RouterBridge.h"

Arduino_LED_Matrix matrix;

char text[50];

void setup() {
  matrix.begin();
  matrix.textFont(Font_5x7);
  matrix.textScrollSpeed(100);
  matrix.clear();
  Bridge.begin();
  Bridge.provide_safe("printLED", printLED);
}

void printLED(String textin) {
  textin.toCharArray(text, 50);
}

void loop() {
  matrix.beginText(0, 1, 127, 0, 0); 
  matrix.print(text);
  matrix.endText(SCROLL_LEFT);
}

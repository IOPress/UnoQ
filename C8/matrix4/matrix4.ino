#include <ArduinoGraphics.h>
#include <Arduino_LED_Matrix.h>

Arduino_LED_Matrix matrix;

void setup() {
  matrix.begin();
  matrix.beginDraw();
  matrix.stroke(0,0,255);
  matrix.fill(1, 0, 0);
  matrix.circle( 6, 3, 5);
  matrix.endDraw();
}

void loop() {
}

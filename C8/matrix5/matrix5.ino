#include <ArduinoGraphics.h>
#include <Arduino_LED_Matrix.h>

Arduino_LED_Matrix matrix;

char text[]="Core Melt Down Warning";

void setup() {
  matrix.begin();
  matrix.textFont(Font_5x7);
  matrix.textScrollSpeed(100);
  matrix.clear(); 
}

void loop() {
  matrix.beginText(0, 1, 1, 0, 0);  
  matrix.print(text);
  matrix.endText(SCROLL_LEFT);
}

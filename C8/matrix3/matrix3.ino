#include <Arduino_LED_Matrix.h>

uint8_t grayScale[104];

Arduino_LED_Matrix matrix;

void setup() {

  for(int i=0;i<104;i++){
    grayScale[i]=i/13;
  }
  matrix.begin();
  matrix.setGrayscaleBits(3);
  matrix.draw(grayScale);
}

void loop() {
}

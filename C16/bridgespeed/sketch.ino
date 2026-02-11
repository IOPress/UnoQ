#include "Arduino_RouterBridge.h"

void getArray(std::vector<uint8_t> data, int size) {
data[0]=data[1];
}
BridgeClass myBridge();

void setup() {
 // Bridge.begin();


  myBridge.provide_safe("getArray", getArray);
  Monitor.begin();
  pinMode(D2, OUTPUT); 
}

void loop() {
  for(int i=0;i<100;i++){
   digitalWrite(D2, HIGH);
   digitalWrite(D2, LOW);
  }
}

#include "Arduino_RouterBridge.h"

void getInt(int32_t data) {
  Monitor.println(data);
}

void getFloat(float data){
  Monitor.println(data); 
}

void getString(String data){
  Monitor.println(data);
}

void getArray(std::vector<uint8_t> data, int size) {
  for (int i = 0; i < size; i++) {
    Monitor.print(data[i]);
    Monitor.print(",");
  }
  Monitor.println();
}

void setup() {
  Bridge.begin();
  Bridge.provide_safe("getInt", getInt);
  Bridge.provide_safe("getFloat", getFloat);
  Bridge.provide_safe("getString", getString);
  Bridge.provide_safe("getArray", getArray);
  Monitor.begin();
}

void loop() {
}

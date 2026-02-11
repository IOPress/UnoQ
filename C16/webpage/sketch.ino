#include "Arduino_RouterBridge.h"

BridgeTCPClient<> client(Bridge);

void setup() {
  Bridge.begin();
  Monitor.begin();
  pinMode(D2, OUTPUT)
  client.connect("example.com", 80);

  client.println("GET / HTTP/1.1");
  client.println("Host: example.com");
  client.println("User-Agent: Arduino");
  client.println("Connection: close");
  client.println();

  while (client.connected()) {
    size_t len = client.available();
    if (len) {
      uint8_t buff[len];
      client.read(buff, len);
      Monitor.write(buff, len);
    }
    yield();
  }
  client.stop();
}

void setup() {
;
}

void loop() {
  digitalWrite(D2, HIGH);
  digitalWrite(D2, LOW);
}

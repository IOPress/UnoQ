
void task1(void *p1, void *p2, void *p3) {
  for (;;) {
    digitalWrite(D2, 1);
  }
}
void task2(void *p1, void *p2, void *p3) {
  for (;;) {
    digitalWrite(D2, 0);
  }
}

K_THREAD_DEFINE(t1, 256,
                task1, NULL, NULL, NULL,
                5, 0, 0);
K_THREAD_DEFINE(t2, 256,
                task2, NULL, NULL, NULL,
                5, 0, 0);

void setup() {
  pinMode(D2, OUTPUT);
}

void loop() {
   digitalWrite(D2, 0);
   digitalWrite(D2, 1);
   digitalWrite(D2, 0);
  }
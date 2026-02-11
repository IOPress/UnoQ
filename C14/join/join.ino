#include <Arduino_RouterBridge.h>

struct k_thread thread_data1;
K_THREAD_STACK_DEFINE(stack1, 200);
struct k_thread thread_data2;
K_THREAD_STACK_DEFINE(stack2, 200);

void task1(void *p1, void *p2, void *p3) {
  long delayTime = random(1000, 5001);
  delay(delayTime);
}
void task2(void *p1, void *p2, void *p3) {
  long delayTime = random(1000, 5001);
  delay(delayTime);
}

void setup() {
  Monitor.begin();
  pinMode(D2, OUTPUT);
  static k_tid_t my_tid1 = k_thread_create(&thread_data1, stack1,
                                           K_THREAD_STACK_SIZEOF(stack1),
                                           task1,
                                           NULL, NULL, NULL,
                                           5, 0, K_NO_WAIT);
  k_tid_t my_tid2 = k_thread_create(&thread_data2, stack2,
                                    K_THREAD_STACK_SIZEOF(stack2),
                                    task2,
                                    NULL, NULL, NULL,
                                    5, 0, K_NO_WAIT);
  k_thread_join(my_tid1, K_FOREVER);
  Monitor.println("task1 complete");
  k_thread_join(my_tid2, K_FOREVER);
  Monitor.println("task2 complete");
}
void loop() {
}
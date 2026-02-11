struct k_thread thread_data1;
K_THREAD_STACK_DEFINE(stack1, 500);
struct k_thread thread_data2;
K_THREAD_STACK_DEFINE(stack2, 500);

struct k_mutex mylock;
volatile int64_t count = 0;

void task1(void *p1, void *p2, void *p3) {

  for (int i = 0; i < 0xFFFFFF; i++) {
    k_mutex_lock(&mylock, K_FOREVER);
    count = count + 1;
    k_mutex_unlock(&mylock);
  }
}
void task2(void *p1, void *p2, void *p3) {

  for (int i = 0; i < 0xFFFFFF; i++) {
    k_mutex_lock(&mylock, K_FOREVER);
    count = count + 1;
    k_mutex_unlock(&mylock);
  }
}


void setup() {
  k_mutex_init(&mylock);

  Serial.begin(115200);
  //Serial.write("start\n");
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
  int t = micros();
  k_thread_join(my_tid1, K_FOREVER);
  k_thread_join(my_tid2, K_FOREVER);
  t = micros() - t;
  Serial.println(t / 1000);
  Serial.print(count, HEX);
}

void loop() {
}

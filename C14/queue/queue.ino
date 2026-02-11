struct k_thread thread_data1;
K_THREAD_STACK_DEFINE(stack1, 500);
struct k_thread thread_data2;
K_THREAD_STACK_DEFINE(stack2, 500);

int64_t count = 0;
struct k_msgq my_msgq;

void task1(void *p1, void *p2, void *p3) {
  for (;;) {
    k_msgq_put(&my_msgq, &count, K_FOREVER);
    count++;  
  }
}
void task2(void *p1, void *p2, void *p3) {
  int64_t data;
  for (;;) {
    k_msgq_get(&my_msgq, &data, K_FOREVER);
    Serial.println(data);
    Serial.println(k_msgq_num_used_get(&my_msgq));	
  }
}


void setup() {
  Serial.begin(115200);
  k_msgq_alloc_init(&my_msgq, sizeof(int64_t), 10);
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
}

void loop() {
}

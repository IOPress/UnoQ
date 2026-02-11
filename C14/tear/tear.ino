#include <zephyr/syscalls/random.h>
struct k_thread thread_data1;
K_THREAD_STACK_DEFINE(stack1, 200);
struct k_thread thread_data2;
K_THREAD_STACK_DEFINE(stack2, 200);


char state1[] = "RUNNING";
char state2[] = "STOPPED";
char state[20];
char proof[20];
boolean done = false;

void task1(void *p1, void *p2, void *p3) {
  for (;;) {
    //   k_sched_lock();
    for (size_t i = 0; i < strlen(state1) + 1; i++) {
      state[i] = state1[i];
    }
    //   k_sched_unlock();
    if ((strcmp(state, state2) != 0) && (strcmp(state, state1) != 0)) {
      strcpy(proof, state);
      done = true;
      int r;
      sys_rand_get(&r, 1);
      delay(r * 10);
    }
  }
}
void task2(void *p1, void *p2, void *p3) {
  for (;;) {
    //   k_sched_lock();
    for (size_t i = 0; i < strlen(state2) + 1; i++) {
      state[i] = state2[i];
    }
    //    k_sched_unlock();
    //   k_sched_lock();
    if ((strcmp(state, state2) != 0) && (strcmp(state, state1) != 0)) {
      strcpy(proof, state);
      done = true;
    }
  }
}

void setup() {
  Serial.begin(115200);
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
  if (done) {
    done = false;
    Serial.write(proof);
    Serial.write("\n\r");
  }
}
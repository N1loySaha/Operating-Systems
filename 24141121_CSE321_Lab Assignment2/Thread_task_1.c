#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

void* funcThread(void* arg) {
    int thread_num = *((int*)arg); 
    printf("thread-%d running\n", thread_num);
    printf("thread-%d closed\n", thread_num);
    return NULL;
}

int main() {
    pthread_t t1, t2, t3, t4, t5;
    int thread_nums[5] = {1, 2, 3, 4, 5};  

    pthread_create(&t1, NULL, funcThread, &thread_nums[0]);
    pthread_join(t1, NULL);  

    pthread_create(&t2, NULL, funcThread, &thread_nums[1]);
    pthread_join(t2, NULL);  

    pthread_create(&t3, NULL, funcThread, &thread_nums[2]);
    pthread_join(t3, NULL);  

    pthread_create(&t4, NULL, funcThread, &thread_nums[3]);
    pthread_join(t4, NULL);  

    pthread_create(&t5, NULL, funcThread, &thread_nums[4]);
    pthread_join(t5, NULL);  

    return 0;
}

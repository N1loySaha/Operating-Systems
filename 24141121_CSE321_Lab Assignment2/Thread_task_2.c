#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 5

void* printNumbers(void* arg);

int main() {
    pthread_t threads[NUM_THREADS];         
    int thread_nums[NUM_THREADS] = {1, 2, 3, 4, 5}; 

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, printNumbers, &thread_nums[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void* printNumbers(void* arg) {
    int thread_num = *((int*)arg); 
    int start = (thread_num - 1) * 5 + 1; 

    for (int i = start; i < start + 5; i++) {
        printf("Thread %d prints %d\n", thread_num, i);
    }
    return NULL;
}

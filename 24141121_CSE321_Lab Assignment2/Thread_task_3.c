#include <stdio.h>
#include <string.h>
#include <pthread.h>

int ascii_sum(const char* username) {
    int sum = 0;
    for (int i = 0; i < strlen(username); i++) {
        sum += (int)username[i]; 
    }
    return sum;
}

typedef struct {
    char username[100];  
    int ascii_sum;       
} ThreadData;

ThreadData thread_data[3];  

void* calculate_sum_thread(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    data->ascii_sum = ascii_sum(data->username); 
    pthread_exit(NULL);
}

void* compare_sums_thread(void* arg) {
    int sum1 = thread_data[0].ascii_sum;
    int sum2 = thread_data[1].ascii_sum;
    int sum3 = thread_data[2].ascii_sum;

    if (sum1 == sum2 && sum2 == sum3) {
        printf("Youreka\n");
    } else if (sum1 == sum2 || sum2 == sum3 || sum1 == sum3) {
        printf("Miracle\n");
    } else {
        printf("Hasta la vista\n");
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2, t3, t4;

    for (int i = 0; i < 3; i++) {
        printf("Enter username %d: ", i + 1);
        fgets(thread_data[i].username, 100, stdin);
        thread_data[i].username[strcspn(thread_data[i].username, "\n")] = '\0';
    }

    pthread_create(&t1, NULL, calculate_sum_thread, (void*)&thread_data[0]);
    pthread_create(&t2, NULL, calculate_sum_thread, (void*)&thread_data[1]);
    pthread_create(&t3, NULL, calculate_sum_thread, (void*)&thread_data[2]);


    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    pthread_create(&t4, NULL, compare_sums_thread, NULL);
    pthread_join(t4, NULL);

    return 0;
}

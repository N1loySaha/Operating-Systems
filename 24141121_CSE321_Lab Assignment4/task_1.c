#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX 10   
#define BUFLEN 6 

#define NUMTHREAD 2 

void *consumer(void *id);
void *producer(void *id);

char buffer[BUFLEN];   
char source[BUFLEN];   

int pCount = 0;        
int cCount = 0;        
int buflen;            

pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t nonEmpty = PTHREAD_COND_INITIALIZER;
pthread_cond_t full = PTHREAD_COND_INITIALIZER;

#define BUFLEN 6 

char source[BUFLEN];   

int main() {
    pthread_t thread[NUMTHREAD];
    strncpy(source, "abcdef", BUFLEN);  
    buflen = BUFLEN;   

    pthread_create(&thread[0], NULL, producer, (void *)&thread[0]);
    pthread_create(&thread[1], NULL, consumer, (void *)&thread[1]);

    pthread_join(thread[0], NULL);
    pthread_join(thread[1], NULL);

    return 0;
}


void *producer(void *id) {
    int count = 0; 
    while (count < MAX) {
        pthread_mutex_lock(&count_mutex); 

        while (pCount - cCount == BUFLEN) { 
            pthread_cond_wait(&full, &count_mutex); 
        }

        buffer[pCount % BUFLEN] = source[pCount % buflen];
        printf("%d produced %c by Thread %ld\n", pCount, buffer[pCount % BUFLEN], (long)id);
        pCount++;
        count++;

        pthread_cond_signal(&nonEmpty);

        pthread_mutex_unlock(&count_mutex); 
        sleep(1); 
    }
    return NULL;
}

void *consumer(void *id) {
    int count = 0; 
    while (count < MAX) {
        pthread_mutex_lock(&count_mutex); 

        while (pCount == cCount) { 
            pthread_cond_wait(&nonEmpty, &count_mutex); 
        }

        printf("%d consumed %c by Thread %ld\n", cCount, buffer[cCount % BUFLEN], (long)id);
        cCount++;
        count++;

        pthread_cond_signal(&full);

        pthread_mutex_unlock(&count_mutex); 
        sleep(1); 
    }

    while (cCount < pCount) {
        pthread_mutex_lock(&count_mutex);

        printf("%d consumed %c by Thread %ld\n", cCount, buffer[cCount % BUFLEN], (long)id);
        cCount++;

        pthread_mutex_unlock(&count_mutex);
        sleep(1);
    }

    return NULL;
}

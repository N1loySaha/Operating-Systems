#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define MaxCrops 5       
#define warehouseSize 5  
sem_t empty;             
sem_t full;              
pthread_mutex_t mutex;   

char crops[warehouseSize] = {'R', 'W', 'P', 'S', 'M'};

char warehouse[warehouseSize] = {'N', 'N', 'N', 'N', 'N'};

void *Farmer(void *far) {
    int farmer_id = *((int *)far);
    for (int i = 0; i < MaxCrops; i++) {
        sem_wait(&empty); 
        pthread_mutex_lock(&mutex); 

        for (int j = 0; j < warehouseSize; j++) {
            if (warehouse[j] == 'N') {
                warehouse[j] = crops[j]; 
                printf("Farmer %d: Insert crops %c at room %d\n", farmer_id, crops[j], j);
                break;
            }
        }

        pthread_mutex_unlock(&mutex); 
        sem_post(&full);  

        pthread_mutex_lock(&mutex);
        printf("Farmer%d: ", farmer_id);
        for (int k = 0; k < warehouseSize; k++) {
            printf("%c", warehouse[k]);
        }
        printf("\n");
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *ShopOwner(void *sho) {
    int shopowner_id = *((int *)sho);
    for (int i = 0; i < MaxCrops; i++) {
        sem_wait(&full); 
        pthread_mutex_lock(&mutex); 

        for (int j = 0; j < warehouseSize; j++) {
            if (warehouse[j] != 'N') {
                printf("Shop owner %d: Remove crops %c from room %d\n", shopowner_id, warehouse[j], j);
                warehouse[j] = 'N'; 
                break;
            }
        }

        pthread_mutex_unlock(&mutex); 
        sem_post(&empty);  

        pthread_mutex_lock(&mutex);
        printf("ShopOwner%d: ", shopowner_id);
        for (int k = 0; k < warehouseSize; k++) {
            printf("%c", warehouse[k]);
        }
        printf("\n");
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t Far[5], Sho[5];
    int a[5] = {1, 2, 3, 4, 5}; 

    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, warehouseSize); 
    sem_init(&full, 0, 0);              

    for (int i = 0; i < 5; i++) {
        pthread_create(&Far[i], NULL, Farmer, (void *)&a[i]);
    }

    for (int i = 0; i < 5; i++) {
        pthread_create(&Sho[i], NULL, ShopOwner, (void *)&a[i]);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(Far[i], NULL);
        pthread_join(Sho[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}

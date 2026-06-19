#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/types.h>

struct shared {
    char sel[100];
    int b;
};

void child_process(int fd[2], struct shared *shm);
void parent_process(int fd[2], struct shared *shm, int shmid);

int main() {
    int shmid;
    key_t key = 777; 
    struct shared *shm;
       
    shmid = shmget(key, sizeof(struct shared), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }    
    
    shm = (struct shared *)shmat(shmid, NULL, 0);
    if (shm == (void *)-1) {  
        perror("shmat");
        exit(1);
    }

    shm->b = 1000;

    int fd[2];
    pipe(fd);

    pid_t pid = fork();

    if (pid > 0) { 
        parent_process(fd, shm, shmid);
    } else if (pid == 0) { 
        child_process(fd, shm);
    }

    return 0;
}

void parent_process(int fd[2], struct shared *shm, int shmid) {
    close(fd[0]); 

    printf("Provide Your Input From Given Options:\n");
    printf("1. Type a to Add Money\n");
    printf("2. Type w to Withdraw Money\n");
    printf("3. Type c to Check Balance\n");
    fgets(shm->sel, sizeof(shm->sel), stdin);
    shm->sel[strcspn(shm->sel, "\n")] = 0; 
    
    printf("Your selection: %s\n", shm->sel);

    write(fd[1], "done", 4);

    wait(NULL);

    char message[100];
    read(fd[0], message, sizeof(message));
    printf("%s\n", message);
    
    shmdt(shm);
    shmctl(shmid, IPC_RMID, NULL);
}

void child_process(int fd[2], struct shared *shm) {
    close(fd[1]); 

    char signal[5];
    read(fd[0], signal, sizeof(signal));

    if (strcmp(shm->sel, "a") == 0) { // Add money
        int amount;
        printf("Enter amount to be added:\n");
        scanf("%d", &amount);
        
        if (amount > 0) {
            shm->b += amount;
            printf("Balance added successfully\n");
            printf("Updated balance after addition:\n%d\n", shm->b);
        } else {
            printf("Adding failed, Invalid amount\n");
        }

    } else if (strcmp(shm->sel, "w") == 0) { // Withdraw money
        int amount;
        printf("Enter amount to be withdrawn:\n");
        scanf("%d", &amount);

        if (amount > 0 && amount <= shm->b) {
            shm->b -= amount;
            printf("Balance withdrawn successfully\n");
            printf("Updated balance after withdrawal:\n%d\n", shm->b);
        } else {
            printf("Withdrawal failed, Invalid amount\n");
        }

    } else if (strcmp(shm->sel, "c") == 0) { // Check balance
        printf("Your current balance is:\n%d\n", shm->b);
    } else {
        printf("Invalid selection\n");
    }
    
    shmdt(shm);
    exit(0);
}

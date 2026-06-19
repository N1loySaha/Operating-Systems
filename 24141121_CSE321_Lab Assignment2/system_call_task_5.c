#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t child_pid, grandchild_pid1, grandchild_pid2, grandchild_pid3;

    child_pid = fork();

    if (child_pid < 0) {
        perror("Fork failed for child");
        exit(1);
    }

    if (child_pid == 0) {  
        printf("Child process ID: %d\n", getpid());

        grandchild_pid1 = fork();

        if (grandchild_pid1 < 0) {
            perror("Fork failed for grandchild 1");
            exit(1);
        }

        if (grandchild_pid1 == 0) {  
            printf("Grandchild process 1 ID: %d\n", getpid());
            exit(0);
        }

        grandchild_pid2 = fork();

        if (grandchild_pid2 < 0) {
            perror("Fork failed for grandchild 2");
            exit(1);
        }

        if (grandchild_pid2 == 0) {  
            printf("Grandchild process 2 ID: %d\n", getpid());
            exit(0);
        }

        grandchild_pid3 = fork();

        if (grandchild_pid3 < 0) {
            perror("Fork failed for grandchild 3");
            exit(1);
        }

        if (grandchild_pid3 == 0) {  
            printf("Grandchild process 3 ID: %d\n", getpid());
            exit(0);
        }

        wait(NULL);  
        wait(NULL);  
        wait(NULL);  

        exit(0);  
    } else {  
        printf("Parent process ID: %d\n", getpid());

        wait(NULL);
    }

    return 0;
}

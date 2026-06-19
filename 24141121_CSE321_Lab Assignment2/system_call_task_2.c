#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    pid_t pid_parent, pid_child;

    pid_parent = fork();

    if (pid_parent < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid_parent == 0) {

        pid_child = fork();

        if (pid_child < 0) {
            perror("Fork failed");
            return 1;
        } else if (pid_child == 0) {
            printf("I am grandchild\n");
        } else {
            wait(NULL);  
            printf("I am child\n");
        }
    } else {
        wait(NULL);  
        printf("I am parent\n");
    }

    return 0;
}

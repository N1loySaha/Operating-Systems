#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int process_count = 1;  

void check_and_create_child(pid_t pid) {
    if (pid > 0 && pid % 2 == 1) {  
        pid_t new_pid = fork();  
        if (new_pid == 0) {
            exit(0);  
        }
        process_count++;  
    }
}

int main() {
    pid_t a, b, c;

    a = fork();
    if (a == 0) {
        exit(0);  
    }
    process_count++;  

    check_and_create_child(a);

    b = fork();
    if (b == 0) {
        exit(0);  
    }
    process_count++;  

    check_and_create_child(b);

    c = fork();
    if (c == 0) {
        exit(0);  
    }
    process_count++;  

    check_and_create_child(c);

    while (wait(NULL) > 0);

    printf("Total number of processes created: %d\n", process_count);

    return 0;
}

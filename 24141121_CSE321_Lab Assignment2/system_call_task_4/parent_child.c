#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int compare(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s num1 num2 ...\n", argv[0]);
        return 1;
    }

    int n = argc - 1;  
    int arr[n];

    for (int i = 0; i < n; i++) {
        arr[i] = atoi(argv[i + 1]);
    }

    int fd[2];  
    pipe(fd);   

    pid_t pid = fork();  

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    if (pid == 0) {  
        close(fd[0]);

        qsort(arr, n, sizeof(int), compare);

        write(fd[1], arr, sizeof(arr));

        close(fd[1]);

        exit(0);  
    } else {  
        close(fd[1]);

        wait(NULL);

        read(fd[0], arr, sizeof(arr));

        close(fd[0]);

        for (int i = 0; i < n; i++) {
            if (arr[i] % 2 == 0) {
                printf("%d is even\n", arr[i]);
            } else {
                printf("%d is odd\n", arr[i]);
            }
        }
    }

    return 0;
}

//when the code starts execution, give input in the terminal as: "./parent_child 10 20 25 1 11 74 47 69" 

#include <stdio.h>
#include <fcntl.h>     
#include <unistd.h>    
#include <string.h>    

    // Check if the file name is provided
int main(int argc, char *argv[]) { 
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];  
    int file_descriptor;

    file_descriptor = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (file_descriptor < 0) {
        perror("Error opening file");
        return 1;
    }

    char input[256];  

    while (1) {
        printf("Enter a string to write to the file (enter -1 to quit): ");
        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "-1") == 0) {
            break;
        }

        write(file_descriptor, input, strlen(input));
        write(file_descriptor, "\n", 1);  
    }

    close(file_descriptor);

    printf("Data successfully written to the file '%s'.\n", filename);
    return 0;
}

// when the code is in execution, give input in terminal as: "./system_call_task_1 "filename.txt""
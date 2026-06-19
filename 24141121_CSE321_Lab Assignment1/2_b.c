#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void removeExtraSpaces(const char *input, char *output);

int main() {
    FILE *inputFile;
    FILE *outputFile;
    char userInput[BUFFER_SIZE];
    char cleanedText[BUFFER_SIZE];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    if (fgets(userInput, sizeof(userInput), inputFile) == NULL) {
        perror("Error reading input file");
        fclose(inputFile);
        return EXIT_FAILURE;
    }
    fclose(inputFile);
    userInput[strcspn(userInput, "\n")] = '\0';

    removeExtraSpaces(userInput, cleanedText);

    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        return EXIT_FAILURE;
    }

    fprintf(outputFile, "%s\n", cleanedText);
    fclose(outputFile);

    printf("Processed text written to output.txt\n");

    return 0;
}

void removeExtraSpaces(const char *input, char *output) {
    int i = 0, j = 0;
    int inputLength = strlen(input);

    while (i < inputLength) {
        if (!(input[i] == ' ' && (i == 0 || input[i - 1] == ' '))) {
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0';
}

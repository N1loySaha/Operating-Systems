#include <stdio.h>

int main() {
    int num1, num2, result;
    
    printf("first number: ");
    scanf("%d", &num1);
    
    printf("second number: ");
    scanf("%d", &num2);
    
    if (num1 > num2) {
        result = num1 - num2;
        printf("First number is greater than second number.So, subtraction: %d\n", result);
    } else if (num1 < num2) {
        result = num1 + num2;
        printf("First number is smaller than second number. So addition: %d\n", result);
    } else {
        result = num1 * num2;
        printf("First number is equal to second number.So  multiplication: %d\n", result);
    }

    return 0;
}


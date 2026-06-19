#include <stdio.h>

void print_perfect_numbers(int lower, int upper) {
    for (int i = lower; i <= upper; i++) {
        if (isPerfect(i)) {
            printf("%d\n", i);
        }
    }
}


int isPerfect(int num) {
    int sum = 0;


    for (int i = 1; i <= num / 2; i++) {
        if (num % i == 0) {
            sum += i;
        }
    }


    return (sum == num);
}


int main() {
    int lower, upper;

    printf("Enter lower bound: ");
    scanf("%d", &lower);
    printf("Enter upper bound: ");
    scanf("%d", &upper);

    printf("Perfect numbers between %d and %d are:\n", lower, upper);
    print_perfect_numbers(lower, upper);

    return 0;
}

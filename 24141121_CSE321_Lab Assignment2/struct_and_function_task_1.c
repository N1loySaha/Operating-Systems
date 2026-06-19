#include <stdio.h>

struct Food {
    int quantity;
    float price;
};

float calculate_total(struct Food item) {
    return item.quantity * item.price;
}

int main() {
    struct Food paratha, vegetable, water;
    int people;
    float total_bill, individual_share;

 
    printf("Quantity Of Paratha: ");
    scanf("%d", &paratha.quantity);
    printf("Unit Price: ");
    scanf("%f", &paratha.price);


    printf("Quantity Of Vegetables: ");
    scanf("%d", &vegetable.quantity);
    printf("Unit Price: ");
    scanf("%f", &vegetable.price);

    printf("Quantity Of Mineral Water: ");
    scanf("%d", &water.quantity);
    printf("Unit Price: ");
    scanf("%f", &water.price);

    printf("Number of People: ");
    scanf("%d", &people);

    total_bill = calculate_total(paratha) + calculate_total(vegetable) + calculate_total(water);

    individual_share = total_bill / people;

    printf("Individual people will pay: %.2f tk\n", individual_share);

    return 0;
}

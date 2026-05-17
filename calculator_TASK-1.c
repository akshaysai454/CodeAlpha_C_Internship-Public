#include <stdio.h>

int main(void) {
    double num1, num2, result;
    int choice;

    printf("CALCULATOR APP\n");

    
    printf("Enter first number: ");
    if (scanf("%lf", &num1) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Enter second number: ");
    if (scanf("%lf", &num2) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    //  menu
    printf("\nSelect an operation:\n");
    printf("1. Add\n2. Subtract\n3. Divide\n4. Multiply\n");
    printf("Enter choice (1-4): ");
    scanf("%d", &choice);

    printf("\nResult: ");
    switch (choice) {
        case 1:
            result = num1 + num2;
            printf("%.2f + %.2f = %.2f\n", num1, num2, result);
            break;

        case 2:
            result = num1 - num2;
            printf("%.2f - %.2f = %.2f\n", num1, num2, result);
            break;

        case 3:
            
            if (num2 == 0) {
                printf("Error! Division by zero is undefined.\n");
            } else {
                result = num1 / num2;
                printf("%.2f / %.2f = %.2f\n", num1, num2, result);
            }
            break;

        case 4:
            result = num1 * num2;
            printf("%.2f * %.2f = %.2f\n", num1, num2, result);
            break;

        default:
            printf("Invalid selection. Please run the program again.\n");
            break;
    }

    return 0;
}

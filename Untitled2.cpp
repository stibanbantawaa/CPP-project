#include <stdio.h>

int main() {
    char choice;
    float num1, num2, result;

    // Ask user to input operator choice
    printf("Enter operation character (a for add, s for subtract, m for multiply, d for divide): ");
    scanf(" %c", &choice);  // space before %c to ignore any leftover newline

    // Ask user to input two numbers
    printf("Enter two numbers: ");
    scanf("%f %f", &num1, &num2);

    // Perform operation based on user choice
    switch (choice) {
        case 'a':
            result = num1 + num2;
            printf("Result = %.2f\n", result);
            break;

        case 's':
            result = num1 - num2;
            printf("Result = %.2f\n", result);
            break;

        case 'm':
            result = num1 * num2;
            printf("Result = %.2f\n", result);
            break;

        case 'd':
            if (num2 != 0)
                result = num1 / num2;
            else {
                printf("Error: Division by zero is not allowed.\n");
                return 1;
            }
            printf("Result = %.2f\n", result);
            break;

        default:
            printf("Invalid operation character entered!\n");
    }

    return 0;
}

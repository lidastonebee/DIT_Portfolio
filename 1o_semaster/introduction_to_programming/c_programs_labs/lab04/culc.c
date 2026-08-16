#include <stdio.h>

int main () {
    char symbol;
    long long int number1, number2, result;
    printf ("Please enter the first number: ");
    if (scanf("%lld", &number1) != 1) {
     printf("Invalid input for the first number.\n");
     return 1;
     } 
    printf ("Please enter the second number: ");
    if (scanf("%lld", &number2) != 1) {
     printf("Invalid input for the second number.\n");
     return 1; 
     } 
    printf ("Please enter a symbol (+/-): ");
    scanf(" %c", &symbol);
    if (symbol == '+') {
        printf("You chose addition (+)\n");
        result = number1 + number2;
        printf("The result is: %lld\n", result);
    }
    else if (symbol == '-') {
        printf("You chose subtraction (-)\n");
        result = number1 - number2;
        printf("The result is: %lld\n", result);
    }
    else {
       printf("Invalid input for the symbol\n");
        return 1;
    }
    return 0;
}

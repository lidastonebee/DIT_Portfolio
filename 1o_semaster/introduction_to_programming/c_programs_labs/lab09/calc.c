#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {
    if (argc != 4) { 
        printf("Run the program again like this: ./calc <num0> <operator> <num1> \n");
        return 1;
    }
    int num0 = atoi(argv[1]);
    char operator = *argv[2];
    int num1 = atoi(argv[3]);
    int result = 0;
    if (operator == '+') {
        result = num0 + num1;
    }
    else if (operator == '-') {
        result = num0 - num1;
    }
    else if (operator == '*') { // Rum this in the command line like this: ./calc  72 \* 9
        result = num0 * num1;
    }
    else if (operator == '%') {
        if (num1 !=0){ 
            result = num0 / num1;
        }
    }
    printf("The result is: %d\n", result);
    return 0;
}
/* File: gcd.c */
/* Author: Amaryllis Papoutsa */
/* Description: This program calculates the greatest common divisor of two numbers given from the user. */

#include <stdio.h>
#include <stdlib.h> /* Necessary header file for the management of arguments as data input from the command line. (e.g. the function atoll). */

long long gcd (long long num0, long long num1) {
    if (!(num0 % num1)) { /* Base case. */
        return num1;
    }
    else {
        return gcd (num1, num0 % num1); /* Recursive case. */
    } 
}

int main(int argc, char ** argv) {
    if (argc != 3) {
        printf("Usage: ./gcd <num0> <num1>\n");
        return 1;
    }
    long long num0 = atoll(argv[1]);
    long long num1 = atoll(argv[2]);
    if ( (num0 < -1000000000000000000LL || num0 > 1000000000000000000LL) || (num1 < -1000000000000000000LL || num1 > 1000000000000000000LL)) { /* Validation for values ​​less than or greater than the given value range. */
        printf("Invalid numbers! The numbers must be in the range of -10^18 to 10^18.\n");
        return 1;
    }
    if (num0 < 0) { /* Converting a negative number to a positive one. */
        num0 *= -1;
    }
    if (num1 < 0) {
        num1 *= -1;
    }
    if (num0 == 0 || num1 == 0) { /* The case in which we have to manage the number zero. */
        printf("Cannot calculate GCD because both numbers must be non-zero.\n");
        return 1;
    }
    printf("gcd(%lld,%lld) = %lld\n", num0, num1, gcd(num0,num1)); /* Call of function gcd. */
    return 0;
}

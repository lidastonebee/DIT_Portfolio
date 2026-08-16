#include <stdio.h>
#include <stdlib.h>

long long gcd(long long num0, long long num1) {
    while (num1 != 0) {
        long long temp = num1;
        num1 = num0 % num1;
        num0 = temp;
    }
    return num0;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Run this program as ./gcd <num0> <num1>\n");
        return 1;
    }

    char *endptr;
    long long num0 = strtoll(argv[1], &endptr, 10);
    if (*endptr != '\0') {
        printf("Invalid input for the first number.\n");
        return 1;
    }

    long long num1 = strtoll(argv[2], &endptr, 10);
    if (*endptr != '\0') {
        printf("Invalid input for the second number.\n");
        return 1;
    }

    if (num0 == 0 || num1 == 0) {
        printf("Both numbers must be non-zero.\n");
        return 1;
    }

    printf("The Greatest Common Divisor (GCD) of numbers %lld and %lld is: %lld\n", num0, num1, gcd(num0, num1));
    return 0;
}

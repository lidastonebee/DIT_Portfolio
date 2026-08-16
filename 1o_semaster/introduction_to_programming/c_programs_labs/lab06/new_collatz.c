#include <stdio.h>
#define N 950000001

int isodd(unsigned long long n) {
    if (n % 2 != 0){
        return 1;
    }
    else {
        return 0;
    }
    //return n % 2;
}

int collatz_recursive(unsigned long long n) {
    //printf("%llu\n", n);
    if (n == 1) {
        return 1;
    }
    else if (isodd(n)){
        return collatz_recursive(3 * n + 1) + 1;
    }
    else {
        return collatz_recursive(n / 2) + 1;  
    } 
}

int main () {
    printf("Number to find the length of the collatz sequence: %d\n", N);
    //collatz_it(N);
    printf("Iterative result: %d\n", collatz_recursive(N));
    printf("Recursive result: %d\n", collatz_recursive(N));
    return 0;
}


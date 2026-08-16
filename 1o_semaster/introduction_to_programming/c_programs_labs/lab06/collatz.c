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

int collatz_it(unsigned long long n) {
    int count = 1;
    while (n != 1) {
        //printf("%llu\n", n);
        if (isodd(n) == 0) {
            n = n / 2;
        }
        else {
            n = 3 * n + 1;
        }
        count++;
    }
    //printf("%llu\n", n);
    return count;
}

int main () {
    printf("Number to find the length of the collatz sequence: %d\n", N);
    //collatz_it(N);
    printf("Iterative result: %d\n", collatz_it(N));
    printf("Recursive result: %d\n", collatz_it(N));
    return 0;
}

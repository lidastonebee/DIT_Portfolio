#include <stdio.h>

int isodd(int n) {
    if (n % 2 != 0){
        return 1;
    }
    else {
        return 0;
    }
    //return n % 2;
}

int main () {
    int n;
    printf("Please enter a number: ");
    scanf("%d", &n);
    isodd(n);
}
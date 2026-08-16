#include <stdio.h>

int count = 0;
int fib(int n) {
    count++;
    if (n == 0){
        return 0;
    }
    else if (n == 1){
        return 1;
    }
    else {
        return fib(n - 1) + fib(n - 2);
    }
}

int main () {
    int i,n;
    printf("How many fibonacci terms would you like: ");
    scanf("%d", &n);
    for (i = 1; i <= n; i++) {
      printf("fib(%d) = %d\n", i, fib(i));  
    }
    printf("Number of retrospectives calls: %d\n", count);
    return 0;
}
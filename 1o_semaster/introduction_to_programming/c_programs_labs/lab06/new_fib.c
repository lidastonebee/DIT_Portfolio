#include <stdio.h>

int ifib(int n) {
    int i, fn = 0, fn1 = 1, fn2 = 0;
    for (i = 2; i <= n; i++) {
        fn = fn1 + fn2;
        fn2 = fn1;
        fn1 = fn;
    }
    return fn;
}

int main () {
    printf("How many fibonacci terms there are between number 28 and 35?\n");
    printf("%d\n", ifib(28) + ifib(35));
    return 0;
}

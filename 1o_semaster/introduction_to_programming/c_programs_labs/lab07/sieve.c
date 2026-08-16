# include <stdio.h>
# define N 50

int main () {
    int A[N];
    int i, j;
    for (i = 2; i <= N - 1; i++) {
        A[i] = 1;
    }
    for (i = 2; i * i <= N - 1; i++) {
        if (A[i] != 0) {
            for (j = i * i; j <= N- 1; j += i) {
                A[j] = 0;
            }
        }
    }
    for (i = 2; i <= N - 1; i++) {
        if (A[i] == 1) {
            printf ("%d is a prime number\n", i);
        }
    }
    return 0;
}


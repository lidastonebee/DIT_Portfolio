# include <stdio.h>

void goodf(int x, int y, int *sum, int *diff) {
*sum = x + y;
*diff = x - y;
}

int main () {
    int sum = 0, diff = 0, a, b;
    printf("Please enter two numbers:\n");
    scanf("%d %d", &a, &b);
    goodf(a, b, &sum, &diff);
    printf("%d, %d\n", sum, diff);
    return 0;
}

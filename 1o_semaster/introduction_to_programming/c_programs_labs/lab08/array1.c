# include <stdio.h>
# include <stdlib.h>
# define MEMORY_ERROR 222

double average(int *a, int n) {
    int i;
    double sum; 
    for (i = 0; i < n; i++) {
        sum += a[i];
    }
    return (double) sum / n;
}

int main () {
    int n = 0;
    int *pa;
    printf("How many grades do you want?\n");
    scanf("%d", &n);
    pa = malloc(n * sizeof(int));
    if (pa == NULL) {
        return MEMORY_ERROR;
    }
    for (int i = 0; i < n; i++) {
        printf("Please enter a grade: ");
        scanf("%d", pa + i); // &pa[i]
    }
    printf("%.2f\n", average(pa, n));
    free(pa);
    return 0;
}

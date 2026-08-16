# include <stdio.h>

void print_array(int (*array)[10], int n) {
    int i,j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d  ", *(*(array + i) + j));
        }
        printf("\n");
    }
}

void print_array2(int *array, int n, int m) {
    int i,j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("%d  ", *array);
            array++;
        }
        printf("\n");
    }
}

void print_transposed(int (*array)[10], int n) {
    int i, j;
    for (j = 0; j < 10; j++) {
        for (i = 0; i < n; i++) {
            printf("%d  ", *(*(array + i) + j));
        }
        printf("\n");
    }
}

void print_reverse(int (*array)[10], int n) {
    int i,j;
    for (i = 0; i < n; i++) {
        for (j = 9; j >= 0; j--) {
            printf("%d  ", *(*(array + i) + j));
        }
        printf("\n");
    }

}

void print_snake(int (*array)[10], int n) {
    int i,j;
    for (i = 0; i < n; i++) {
        if ((i % 2) == 1)  {
            for (j = 0; j < 10; j++) {
                printf("%d  ", *(*(array + i) + j));
            }
        }
        else {
            for (j = 9; j >= 0; j--) {
                printf("%d  ", *(*(array + i) + j));
            }
        }
    }

}

int main() {
    int a[6][10];
    int i, j;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 10; j++) {
            a[i][j] = i * (5 - i) + j * (9 - j);
        }
    }
    print_array(a, 6);
    print_array2(&a[0][0], 6, 10);
    print_transposed(a, 6);
    print_reverse(a, 6);
    print_snake(a,6);
    return 0;
}


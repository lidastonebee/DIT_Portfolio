# include <stdio.h>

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

void print_array(int (*array)[3], int n) {
    int i,j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d  ", *(*(array + i) + j));
        }
        printf("\n");
    }
}

void print_transposed(int (*array)[3], int n) {
    int i, j;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < n; i++) {
            printf("%d  ", *(*(array + i) + j));
        }
        printf("\n");
    }
}

void print_reverse(int (*array)[3], int n) {
    int i,j;
    for (i = 0; i < n; i++) {
        for (j = 2; j >= 0; j--) {
            printf("%d  ", *(*(array + i) + j));
        }
        printf("\n");
    }

}

void print_snake(int (*array)[3], int n) {
    int i,j;
    for (i = 0; i < n; i++) {
        if ((i % 2) == 1)  {
            for (j = 0; j < 3; j++) {
                printf("%d  ", *(*(array + i) + j));
            }
        }
        else {
            for (j = 2; j >= 0; j--) {
                printf("%d  ", *(*(array + i) + j));
            }
        }
    }
    printf("\n");
}

int main() {
    int a[5][3];
    int i, j;
    int count = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            a[i][j] = count;
            count++;
        }
    }
    printf("Original array:\n");
    print_array(a, 5);
    printf("\nUsing print_array2:\n");
    print_array2(&a[0][0], 5, 3);
    printf("\nTransposed array:\n");
    print_transposed(a, 5);
    printf("\nReversed rows:\n");
    print_reverse(a, 5);
    printf("\nSnake pattern:\n");
    print_snake(a, 5);
    return 0;
}

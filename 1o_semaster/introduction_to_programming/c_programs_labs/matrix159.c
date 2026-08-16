#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void matrixStats(int **mat, int n, int *sum, double *avg, int *minVal, int *maxVal) {
    int summary;
    double average;
    int min = mat[0][0];
    int max = mat[0][0];
    int i,j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (mat[i][j] < min) {
                min = mat[i][j];
            }
            if (mat[i][j] > max) {
                max = mat[i][j];
            }
            summary += mat[i][j];
        }
    } 
    average =  (double)summary / n;
    (*sum) = summary;
    (*avg) = average;
    (*minVal) = min;
    (*maxVal) = max;
}

void transpose(int **mat, int n) {
    int i,j; 
    int temp;
    //
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            temp = mat[i][j];
            mat[j][i] = temp;
        }
    }

}

int isMagicSquare(int **mat, int n) {
    int sumline[n];
    int sumrow[n];
    int sumd1, sumd2;
    int i,j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            sumline[i] = mat[i][j];           
        }
    }

    for (j = 0; j < n; j++) {
        for (i = 0; i < n; i++) {
            sumrow[j] = mat[j][i];           
        }
    }

    for (i = 0; i < n; i++) {
        sumd1 = mat[i][i];
    } 

    for (i = 0; i < n; i++) {
        sumd2 = mat[i][n-i];

    }
    int flag = 0;
    if (sumd1 != sumd2) {
            flag = 1;
        }
    for (i = 0; i < n - 1; i++) {
        if (sumline[i] != sumline[i + 1]) {
            flag = 1;
        }
        if (sumrow[i] != sumrow[i + 1]) {
            flag = 1;
        }

    }
    if (flag = 1) {
        return 0;
    }
    return 1;


}


int main() {
    //number of size
    int n;
    scanf("%d", &n);
    int **mat = malloc(n * sizeof(int *));
    if (mat == NULL) {
        printf("Failed to allocate memory.\n");
        return 1;

    }
    int i,j;
    for (i = 0; i < n; i++) {
        mat[i] = malloc(n * sizeof(int));
        if (mat[i] == NULL) {
            printf("Failed to allocate memery.\n");
            return 1;
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            //printf("Please enter a number:\n");
            scanf("%d", &mat[i][j]);
        }
    }
    int sum = 0, minVal, maxVal;
    double avg = 0;
    matrixStats(mat, n, &sum, &avg, &minVal, &maxVal);
    printf("Sum=%d, Avg=%.2f, Min=%d, Max=%d\n", sum, avg, minVal, maxVal);
    transpose(mat, n);
    printf("Matrix after transpose:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    } 
    int magic = isMagicSquare(mat, n);
    if (magic == 1) {
        printf("Yes, it's  a magic square.\n");
    }
    else {
        printf("No, it's not a magic square.\n");
    }

    for (i = 0; i < n; i++) {
        free (mat[i]);
    } 
    free(mat);
}


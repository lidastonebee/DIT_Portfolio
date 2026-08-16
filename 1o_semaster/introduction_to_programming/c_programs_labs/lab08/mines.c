#include <stdio.h>
#include <stdlib.h>
#define MEMORY_ERROR 222

int main() {
    int i, j;
    int n = 0, m = 0;
    char **arr;

    printf("How many rows do you want?\n");
    scanf("%d", &n);
    printf("How many columns do you want?\n");
    scanf("%d", &m);
    // Consume the newline character left by the last scanf
    getchar();

    arr = malloc(n * sizeof(char *));
    if (arr == NULL) {
        fprintf(stderr, "Failed to allocate rows\n");
        exit(MEMORY_ERROR);
    }
    for (i = 0; i < n; i++) {
        arr[i] = malloc(m * sizeof(char));
        if (arr[i] == NULL) {
            fprintf(stderr, "Failed to allocate column %d\n", i);
            exit(MEMORY_ERROR);
        }
    }

    for (i = 0; i < n; i++) {
        j = 0;
        while (j < m) {
            printf("Please choose a symbol (. for flag and * for mine):\n");
            arr[i][j] = getchar();
            // Consume the newline character left by getchar()
            getchar();
            if (arr[i][j] != '.' && arr[i][j] != '*') {
            printf("Invalid input. Please try again. \n");
                continue;
            }
            j++;
        }
        //for (j = 0; j < m; j++) {
        //    printf("Please choose a symbol (. for flag and * for mine): \n");
        //    scanf(" %c", &arr[i][j]); 
        //}
    }

    printf("\nYour minefield:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("%c ", arr[i][j]);
        }
        printf("\n"); 
    }

    printf("\nModified minefield:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] == '*') {
                printf("* ");
            } else {
                int count = 0;
                if (i > 0 && j > 0 && arr[i-1][j-1] == '*') count++;
                if (i > 0 && arr[i-1][j] == '*') count++;
                if (i > 0 && j < m-1 && arr[i-1][j+1] == '*') count++;
                if (j > 0 && arr[i][j-1] == '*') count++;
                if (j < m-1 && arr[i][j+1] == '*') count++;
                if (i < n-1 && j > 0 && arr[i+1][j-1] == '*') count++;
                if (i < n-1 && arr[i+1][j] == '*') count++;
                if (i < n-1 && j < m-1 && arr[i+1][j+1] == '*') count++;
                printf("%d ", count);
            }
        }
        printf("\n");
    }

    for (i = 0; i < n; i++) {
        free(arr[i]);
    }
    free(arr);

    return 0;
}


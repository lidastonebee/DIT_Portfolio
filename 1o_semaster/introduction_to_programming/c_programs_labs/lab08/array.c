# include <stdio.h>

int main() {
    int a[10][5];
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 5; j++) {
            a[i][j] = 0;
            printf("a[%d][%d]: %d\n", i, j, a[i][j]);
        }
    }
}

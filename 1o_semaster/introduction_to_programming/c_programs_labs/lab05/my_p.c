#include <stdio.h>
#define N 10

int main () {
    int f = 1, limit = 20; /*n, star;*/
    int k;
    //printf("Please enter the hight of the pyramid: ");
    //scanf("%d", &n);
    //printf("Please enter the number of stars adding to the next row: ");
    //scanf("%d", &star);
    int i, j;
    for (i = 1; i <= N; i++){ 
        for (j = 1; j <= limit; j++) {
            putchar(' ');
            if (j == limit) {
                for (j = 1; j <= f; j++) { 
                    for (k = 1; k <= i - 1; k++){
                        putchar(' ');
                    }
                    putchar('*');
                }
                putchar('\n');
                //f += star;
                f += 2;
            }  
        }
        limit += 2;    
    }    
    return 0;
}


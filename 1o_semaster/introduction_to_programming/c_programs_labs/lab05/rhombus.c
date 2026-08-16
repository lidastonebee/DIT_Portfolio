#include <stdio.h>
#define N 10

int main () {
    int i, j;

    
    for (i = 1; i <= N / 2; i++) { 
        
        for (j = i; j <= N - 1; j++) 
            putchar(' ');

        
        for (j = 1; j <= 2 * i - 1; j++) 
            putchar('*');             
        
        
        putchar('\n');
    }


    for (i = N / 2; i >= 1; i--) {
        
        for (j = i; j <= N - 1; j++)
            putchar(' ');

        
        for (j = 1; j <= 2 * i - 1; j++) 
            putchar('*');
        
        
        putchar('\n');
    }

    return 0;
}

# include <stdio.h>
int main () {
    int a[5], i;
    for (i = 0; i < 5; i++) {
        a[i] = i * i;
    }
    for (i = 0; i < 5; i++) {
        printf("The value of a[%d] is: %d\n", i, a[i]);
    } 
    return 0;
}

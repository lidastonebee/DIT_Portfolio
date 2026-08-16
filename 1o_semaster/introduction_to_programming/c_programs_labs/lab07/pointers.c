# include <stdio.h>

void print_array(int *a, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d", *(a + i)); //printf("%d", a[i]);
        printf("\n");
    }
}
int main () {
    int a[8], i, *pa;
    for (i = 0; i < 8; i++) {
        a[i] = i * i;
    }
    pa = &a[0]; // pa = a;
    a[6] = *(a+4);
    *(pa+3) = a[5];
    a[0] = *((pa++)+2);
    *((++pa)+5) = a[1];
    *(&a[5]-1) = *(--pa);
    print_array(a, 8);
    return 0;
}

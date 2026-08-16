#include <stdio.h>
#include <stdlib.h>

struct int_array {
    int arr[1000];
};

int main () {
    struct int_array a,b;
    for (int i = 0; i < 1000; i++) {
        a.arr[i] = i * i;

    }
    b = a;
    for (int i = 0; i < 1000; i++) {
        printf("This is the elements N.%d of struct b: %d\n", i, b.arr[i]);
    }
    return 0;
}
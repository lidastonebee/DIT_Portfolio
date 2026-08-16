# include <stdio.h>

int main () {

    int i;
    double current = 1.0;
    double sum = 0;
    //for (i = 1; i<= 100000000; i++) {

    //current = 1.0 / ((double)i * (double)i);
    //sum += current;
    //}
    i = 1;
    do {
    current = 1.0 / ((double)i * (double)i);
    sum += current;
    i++;
    }
    while (current >= 1.0e-15);
    printf("The result is: %20.18f\n", sum);
    return 0;
}

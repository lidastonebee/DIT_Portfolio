# include <stdio.h>
# include <math.h>

int main () {
    double pi, sum = 0.0, current = 1.0;
    int i =1 ;
    do {
     current = 1.0 / ((double)i * (double)i);
     sum += current;
     i++;
     }
    while (current >= 1.0e-15);
    printf("pi = %10.8f\n", sqrt(6 * sum));
    return 0;
}

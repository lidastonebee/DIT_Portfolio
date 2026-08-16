# include <stdio.h>

int main () {
    int i;
    double current = 1.0, sum = 0.0;
    //int signe = 1;
    for (i = 1; i<= 100; i++) {
     current = 1.0 / ((double)i  * (double)i);
     // sum += signe * current;
     // signe *= -1;
     if (i % 2 == 1) {
      sum += current;
      }
     else {
      sum -= current;
      }
    }
    printf ("Sum = %f\n", sum);
    return 0;

}

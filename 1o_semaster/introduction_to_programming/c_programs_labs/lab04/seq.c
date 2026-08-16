# include <stdio.h>

double harmonic (int n) {
    
    double current = 1.0, sum = 0.0;
    int i, signe = 1;
    for (i = 1; i<= n; i++) {
     current = 1.0 / (double)i;
     sum += signe * current;
     signe *= -1;
    }
    return sum;
}

double leibniz (int n) {

    double current = 1.0, sum = 0.0;
    int i, signe = 1;
    for (i = 1; i<= n; i += 2) {
     current = 1.0 / (double)i;
     sum += signe * current;
     signe *= -1;
    }
    return sum;
}

double zeta_four (int n) {

    double current = 1.0, sum = 0.0;
    int i;
    for (i = 1; i<= n; i++) {
     current = 1.0 / ((double)i * (double)i * (double)i * (double)i);
     sum += current;
    }
    return sum;
}

double wallis (int n) {

    double current = 2.0, p = 1.0;
    int i;
    for (i = 1; i<= n; i += 2) {
     current = (2.0 * i) / (2.0 * i - 1) * (2.0 * i) / (2.0 * i + 1);
     p *= current;
    }
    return p;
}

int main() { 
	int n;
        printf("Enter a number: ");
	scanf("%d", &n);
	printf("The result of function harmonic is: %lf\n", harmonic(n));
        printf("The result of function leibniz is: %lf\n", leibniz(n));
        printf("The result of function zeta_four is: %lf\n", zeta_four(n));
        printf("The result of function wallis is: %lf\n", wallis(n));
	return 0;
}

#include <stdio.h>

#define LIMIT 0.008

int main() {
    float S = 0, c = 1, t = 1; /* Using an additional variable for the absolute value of the current term, in other words the term without the sign */
    int sign = 1;

    while (t > LIMIT) { /* Change the comparison operator because we want the absolute value of the current term to be bigger than the value LIMIT*/
                        /*Replacing the variable 'c' with the variable 't' because we need the absolute value of the current term */
        S = S + c;
        sign = (-1) * sign;
        c = sign * (1.0 / 2) * c;
    if (c > 0) { /* The calculation of the absolute value of the current term */
        t = c;
    }
    else {
        t = -c;
    }
    }

    printf("%f\n", S);
    return 0;
}

/* File: rsa.c */
/* Author: Amaryllis Papoutsa */
/* Description: This program encrypt and decrypt messages given from the user using the RSA algorithm. */

#include <stdio.h> /* Header file for the functions: printf and scanf. */
#include <stdlib.h> /* Header file for the function: atoll. */
#include <string.h> /* Header file for the function: strcmp. */

long long power(long long x, long long n, long long m) {
    if (n == 0) {
        return 1;
    } else if (n % 2 == 0) { /* n is even. */
        long long y = power(x, n / 2, m);
        return (y * y) % m;
    } else { /* n is odd. */
        return (x * power(x, n - 1, m)) % m; /* Avoiding (x % m).*/
    }
}

int isprime(long long n) {
    if (n <= 1) { /* We egnore the numbers one and zero. */
        return 0;
    }
    for (long long i = 2; i * i <= n; i++) { /* We begin the check from the first prime number. In order to avoid the unnecessary extra repetitions we use this optimization: the repetition will stop when i reach the square root of n. */
        if (n % i == 0) { /* Then we found a divisor of n different from number 1 or the same number n. */
            return 0;
        }
    }
    return 1;
}

long long gcd(long long num0, long long num1) {
    while (num1 != 0) { /* The repetition will stop when the remainder equals to zero. */
        long long temp = num1; /* Additional variable in order to keep the value of the second number while the fisrt one change with the value of the remainder of the division. */
        num1 = num0 % num1;
        num0 = temp;
    }
    return num0;
}

int iscoprime(long long a, long long b) {
    return (gcd(a, b) == 1);
}

long long totientfunction(long long p, long long q) {
    return (p - 1) * (q - 1); /* Optimization of totient function. */
}

long long encrypt (long long m, long long e, long long N) {
    return power(m,e,N);
}

long long decrypt (long long c, long long d, long long N) {
    return power(c,d,N);
}

int main(int argc, char ** argv) {
    if (argc != 6) { /* Handling more or less arguments given. */
        printf("Usage: ./rsa enc|dec <exp_exp> <priv_exp> <prime1> <prime2>\n");
        return 1;
    }
    char *op = argv[1]; /* We use a pointer in character to point to the contents of the argument number 1 (the string). */
    long long e = atoll(argv[2]);
    long long d = atoll(argv[3]);
    long long p = atoll(argv[4]);
    long long q = atoll(argv[5]);
    long long m;
    long long N;
    long long crypt; /* Additional variable storing the encrypted or decrypted message respectively. */
    long long phiN = totientfunction(p,q); /* Calculation of fuctions φ(Ν). */
    if ((e < -1000000000000000000LL || e > 1000000000000000000LL) || /* Validation for values ​​less than or greater than the given value range. */
    (d < -1000000000000000000LL || d > 1000000000000000000LL) || 
    (p < -1000000000000000000LL || p > 1000000000000000000LL) || 
    (q < -1000000000000000000LL || q > 1000000000000000000LL) || 
    (m < -1000000000000000000LL || m > 1000000000000000000LL)) {
        printf("Invalid numbers! The numbers must be in the range of -10^18 to 10^18.\n");
        return 1;
    }
    if (strcmp(op, "enc") != 0 && strcmp(op, "dec") != 0) { /* The fuction strcmp compares the characters of the second string with these of the first one given, one by one.*/
        printf("First argument must be 'enc' or 'dec'\n");  /* If the strings are equal the fuction return 0 */
        return 1;                                           /* Checking the correction of the argument given. */
    }
    if (e < 0 ||d < 0 || p < 0 || q < 0) {  /* Negative number check. */
        printf("Negative numbers are not allowed\n");
        return 1;
    }
    if (!(isprime(p)) || !(isprime(q))) { /* Prime check. */
        printf("p and q must be prime\n");
        return 1;
    } 
    if (!(iscoprime(e, phiN))) { /* Coprime check. */
        printf("e is not coprime with phi(N)\n");
        return 1;
    }
    if ((e * d) % phiN != 1) { /* Checking if the number e and d are reverse numbers. */
        printf("e * d mod phi(N) is not 1\n");
        return 1;
    }
    if (scanf("%lld", &m) != 1) { /* Entering the message from the stdin. */
    printf("Invalid input for message m\n");
    return 1;
    }
    if (m < 0) { /*Separate check for the number m, as it given later from the user, when the program is running and not as an argument in the beginning. */
        printf("Negative numbers are not allowed\n");
        return 1;
    }
    N = p * q; /* Calculation of N. */
    if (m >= N) { /* Checking the size of m in relation to N. */
       printf("Message is larger than N\n");
       return 1; 
    }
    if (strcmp(op, "enc") == 0)  { /* Checking for encryption. */
        crypt = encrypt(m, e, N);
        printf("%lld\n", crypt);
    }
    else {                          /* Or decryption. */
        crypt = decrypt(m, d, N);
        printf("%lld\n", crypt);
    }
    return 0;    
}

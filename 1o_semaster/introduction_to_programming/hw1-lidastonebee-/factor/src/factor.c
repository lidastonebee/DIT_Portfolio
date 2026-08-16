#include <math.h>  // Addition for the sqrt function
#include <stdio.h>
#include <stdlib.h>  // Addition for the atoll function

// Function to check if a number is prime
int is_prime(long long n) {
  if (n < 2) return 0;  // Numbers less than 2 are not prime

  // Check up to the square root of n
  for (long long i = 2; i <= sqrt(n); i++) {
    if (n % i == 0) return 0;  // If a divisor is found, it's not prime
  }

  return 1;  // If no divisor is found, the number is prime
}

// Function to factorize a semiprime
void factorize_semiprime(long long N) {
  for (long long i = 2; i <= sqrt(N); i++) {
    if (N % i == 0) {       // If i is a divisor of N
      long long q = N / i;  // Compute the other factor

      // Check if both factors are prime
      if (is_prime(i) && is_prime(q)) {
        printf("Factors: %lld %lld\n", i, q);
        return;
      }
    }
  }

  printf("The number %lld is not semiprime.\n", N);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: ./factor <semiprime>\n");
    return 1;
  }

  long long N = atoll(argv[1]);  // Convert the input to long long

  if (N < 4) {  // Check if the number is large enough to be semiprime
    printf("The number must be greater than or equal to 4.\n");
    return 1;
  }

  factorize_semiprime(N);  // Call the factorization function
  return 0;
}
#include <stdio.h>

unsigned long long factorial(unsigned long long n) {
  if (n <= 1) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

unsigned long long ifactorial(unsigned long long n) {
  unsigned long long i, temp_n = 1;
  for (i = 2; i <= n; i++) {
        temp_n = i * temp_n;
  }
  return temp_n;
}

int main() {
  unsigned long long n;
  printf("Please enter a number: ");
  scanf("%llu", &n);
  printf("The factorial of this number is (calculated using a recursive formula): %llu\n", factorial(n));
  printf("The factorial of this number is (calculated by an iterative process): %llu\n", ifactorial(n));
  return 0;
}

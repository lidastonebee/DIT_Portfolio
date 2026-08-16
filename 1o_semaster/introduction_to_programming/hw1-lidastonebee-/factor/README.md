# Factorization of Semiprime Numbers

## Table of Contents
- [Description](#description)
- [Build And Dependencies](#build-and-dependencies)
- [Usage](#usage)
- [Demo](#demo)
- [Technical Details](#technical-details)

## Description

This program factorizes semiprimes. In other words, it calculates two factors of a semiprime, which are prime.

## Build And Dependencies

In order to run the project you will need the necessary tools: (1) `gcc` and (2) `libgcc-multilib` so as to compile it in 32-bits systems.
In order to install them in Ubuntu system, you run:
```ssh
apt-get install gcc gcc-multilib
```

In order to compile the project, you run:

```ssh
gcc -O3 -Wall -Wextra -Werror -pedantic -o factor factor.c -lm
```
We should not forget the argument `-lm` because otherwish the `math.h` library will not be included in the final program and some fuctions will not be recognized from the compiler.
## Usage

* In order to run the project, we run it with one argument in command line as the following:
```
$ ./factor <semiprime>
```
* If the program is run with arguments that
do not follow the above specifications, it must print a corresponding 
message and return with exit code 1.

* All decimal integers given to the program will be semiprimes and in the range: [0, 2^127]. For any other input, the program
 should terminate with exit code 1.

## Demo

3 examples of running the program follow

```ssh
$ ./factor
Usage: ./factor <semiprime>
$ echo $?
1
$ ./factor 46
Factors: 2 23
$ echo $?
0
$ time ./factor 3068885947967751677
Factorization of number 3068885947967751677:
Factors: 1505776939 2038074743

real    0m12,077s
user    0m12,069s
sys     0m0,009s
```

## Technical Details

Next in the line is the function for the prime numbers checking. My fisrt version follows:
```c
int isprime(long long n) {
    int i, count = 0;
    if (n <= 1) {
        return 0;
    }    
    for (i = 1; i < n + 1; i++) {
        if (!(n % i)) {
            count++;
        }
    }
    if (count == 2) {
        return 1;
    }
    else {
        return 0;
    }
}
```

So, in this implementation, I used a counter in order to check if the number has as its only divisors the number `1` and itself (the number `n`). We done this check inside of a `for` loop, which starts from the number `1` and ends at the next number of the given one, while the iteration step is `1` as well. If the remainder of the division is `0` from the number given and the `i` from the loop, we increase the counter. As a result, when the counter become `2`, it means that the number is prime and when this condition is false then the number is not prime. Also, we completely ignore the numbers `0` and `1` (and of course the negative numbers because the term of prime is valid only in natural numbers larger than number `1`). However, I found a better version of the same fuction, so I made the following changes and my code looked like this:
```c
int is_prime(long long n) {
  if (n < 2) return 0;  
  for (long long i = 2; i <= sqrt(n); i++) {
    if (n % i == 0) return 0;
  }
  return 1;  
}
```
To be more specific, we start checking the numbers from the first prime, number `2` (positive integer numbers smaller than `2` are not prime, that's why we make this control before we start the repetition) and we finish when `i` is larger from the square root of the given number `n`, or when the square of `i` is larger from the given number `n`. In addition, we remove the counter because when the given number `n` is divided with some of the numbers that `i` becomes, then is not prime. So, the fuction `is_prime` return `0` when the number given is not a prime and `1` when the number is prime.

Now the most important part of this project: the `factorize_semiprime` fuction.
```c
void factorize_semiprime(long long N) {
  for (long long i = 2; i <= sqrt(N); i++) {
    if (N % i == 0) {       
      long long q = N / i;  
      if (is_prime(i) && is_prime(q)) {
        printf("Factors: %lld %lld\n", i, q);
        return;
      }
    }
  }
  printf("The number %lld is not semiprime.\n", N);
}
```
This fuction is `void` because we only want to make a control and then to calculate the two factors of the semiprime given (of course if  the number given is semiprime) and finally print the result in the `stdout`. So, the fuction accepts a number `N`, and after that we start searching for a divisor of `N`. In this research we use the same simplification as in the fuction `is_prime` and we start the `for` loop from number `2` and we finish in the square root of the given number `N`. Inside the `for` loop we check if the counter `i` of the `for` loop is a divisor of number `N`. If this is true (if the remainder of the division equals `0`) then we create a new variable `q`, and we insert as value the quotient of the division `N` with `i`. After that, we check if both numbers `i` and `q` are prime with the help of the fuction `is_prime`. If they are, then the fuction will print in the screen of the user the two factors of the given semiprime `N` (from this equation it turns out that: 

$$ q = \frac{N}{i} \Rightarrow q \cdot i = \frac{N}{i} \cdot i \Rightarrow N = q \cdot i $$

) and the program will exit from the fuction `factorize_semiprime`, because the command `return` follows, continues the control in the next part of the program. On the other hand if the `for` loop finished without found any factor of the given number, then a message will appear  on the screen, informing the user that the given number `N` is not semiprime.

Moreover, in the body of the fuction `main`, I have add an additional control.
```c
 if (N < 4) { 
    printf("The number must be greater than or equal to 4.\n");
    return 1;
  }
```
So, if the given number is smaller than `4`, then the program will exit with exit code `1` because these positive integers numbers are not semiprimes and there is no need to check them.
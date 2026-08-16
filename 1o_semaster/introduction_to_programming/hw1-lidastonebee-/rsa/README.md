# Cryptography Algorithm / Rivest–Shamir–Adleman (RSA) Public-Key Cryptosystem

## Table of Contents
- [Description](#description)
- [Build And Dependencies](#build-and-dependencies)
- [Usage](#usage)
- [Demo](#demo)
- [Technical Details](#technical-details)

## Description

This program encrypt and decrypt messages given from the user,
using the [RSA algorithm](https://en.wikipedia.org/wiki/RSA_(cryptosystem)). The steps that are implemented in this project are the same as those that run every time we connect to a remote service, today, on the internet.

## Build And Dependencies

In order to run the project you will need the necessary tools: (1) `gcc` and (2) `libgcc-multilib` so as to compile it in 32-bits systems.
In order to install them in Ubuntu system, you run:
```ssh
apt-get install gcc gcc-multilib
```

In order to compile the project, you run:

```ssh
gcc -O3 -Wall -Wextra -Werror -pedantic -o rsa rsa.c
```
## Usage

* In order to run the project, we run it with five arguments in command line as the following:
```
$  ./rsa <op> <e> <d> <p> <q>
```
* The first argument `<op>` is allowed to be `enc` (for
encryption) and `dec` (for decryption). The remaining arguments must be integers in decimal
system, in the range of [−10^18, 10^18]. If the program is executed with arguments that do not follow the above specifications, it should print a corresponding message and return with exit code 1.


* The program should read the message `m` from standard input as a decimal number also in the range [−10^18, 10^18].

* If the user's input does not meet the constraints of the RSA algorithm
your program should terminate with exit code 1 and corresponding message
errors as we show below in the indicative executions.



## Demo

Some examples of running the program follow

```ssh
$ ./rsa enc 9 3 26 18
p and q must be prime
$ echo $?
1
$ ./rsa dev 9 3 26 18
First argument must be 'enc' or 'dec'
$ echo $?
1
$ echo -63 | ./rsa enc -2 734 59 864
Negative numbers are not allowed
$ echo $?
1
$ echo 43434343 | ./rsa enc 65537 2278459553 62971 38609 | ./rsa dec 65537 2278459553 62971 38609
43434343
$ echo $?
0
$ time echo 741088023 | ./rsa dec 65537 2278459553 62971 38609 
42

real    0m0,031s
user    0m0,008s
sys     0m0,003s
```

## Technical Details

***For all the fuctions we accept that all the numbers given are positive integers, that's why we don't ckeck this condition inside the fuction (we have already done it in the body of fuction `main`).***

One of the most difficult part that I faced was the `power` fuction. To be more specific, in the begining I used this implementation:

```c
long long power(long long base, long long exponent) {
    long long result = 1;
    for (long long i = 1; i < exponent + 1; i++) {
        result *= base;
    }
    return result;
}
```
Although the code was correct, giving the expected results, there was a huge problem. The above code worked only with very small numbers. When the numbers start to become bigger and bigger there were computationally problems, because of the overflow. The type of the variable was `long long integer`, a variable with big range, though the number rising in power were astronomically large so as to fit in this range. Finally, I found a source from Wikipedia with two more efficient codes. The fisrt one was the [Exponentiation By Squaring](https://en.wikipedia.org/wiki/Exponentiation_by_squaring), or in other words the Recursive Version.
```c
long long power(long long x, long long n, long long m) {
    if (n == 0) {
        return 1;
    } else if (n % 2 == 0) {
        long long y = power(x, n / 2, m);
        return (y * y) % m;
    } else {
        return (x * power(x, n - 1, m)) % m;
    }
}
```
I made some changes from the initial code given, because I wanted at the same time the remainder of the division from the exponential, but this time without the squaring, with another given number `m`. Also, I have made a simplification in the last line and writing:
```c
return (x * power(x, n - 1, m)) % m;
```
and not:
```c
return ((x % m) * power(x, n - 1, m)) % m;
```
because number `x` will always be smaller than number `m`, according to the program specifications. (And of course, we avoiding recall again the fuction like this: `power(x, 1, m)` because the result is the same as with the simple expression `x` ). Generally, the equation I used follows:

***a<sup>b</sup> mod m***

***(a · b) mod m = ((a mod m) · (b mod m)) mod m*** 

***When b is even: a<sup>b/2</sup> · a<sup>b/2</sup>***

***When b is odd: a · a<sup>b - 1</sup>***

$$
\text{Modulo Exponentiation} =
\begin{cases}
((a^{b/2} \mod m) \cdot (a^{b/2} \mod m)) \mod m, & \text{if } b \mod 2 = 0 \\
((a \mod m) \cdot (a^{b - 1} \mod m)) \mod m, & \text{if } b \mod 2 = 1
\end{cases}
$$


The second one was the [Modular Exponentiation](https://en.wikipedia.org/wiki/Modular_exponentiation), or in other words the Iterative Version.
 ```c
 long long power(long long base, long long exponent, long long mod) {
    if (mod == 1) {
        return 0; 
    }
    long long result = 1;
    base = base % mod;
    while (exponent > 0) {
       if (exponent % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
       exponent /= 2;
    }
    return result;
}
 ```
Both of them working very well and fast. Although, I noticed few differences. So, my basic question was: *"which one was more efficient?"*. I found out that iterative version was more efficient than the recursive version in terms of both execution speed and memory usage. Specifically,
* Faster: The iterative approach avoids function call overhead, which is significant in recursive functions.
* More memory-efficient: The iterative approach uses constant space, while the recursive version requires O(logn) space for the recursion stack.

In conclusion, for most cases, the iterative version is the better choice, especially when dealing with large exponents, as it is both faster and more memory-efficient. The recursive version is elegant and readable but comes with the overhead of recursion, which can be avoided with an iterative approach. However, I chose the recursive version, because I could understand it more than the iterative version and I was looking for a simple and easy to understand code.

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
 ***For this fuction and for most of them that follow we make the assumption that when the condition (the name of the function, the thing that we want to check) is true the function returns `1` otherwise it returns `0`.***

So, in this implementation, I used a counter in order to check if the number has as its only divisors the number `1` and itself (the number `n`). We done this check inside of a `for` loop, which starts from the number `1` and ends at the next number of the given one, while the iteration step is `1` as well. If the remainder of the division is `0` from the number given and the `i` from the loop, we increase the counter. As a result, when the counter become `2`, it means that the number is prime and when this condition is false then the number is not prime. Also, we completely ignore the numbers `0` and `1` (and of course the negative numbers because the term of prime is valid only in natural numbers larger than number `1`). However, I found a better version of the same fuction, so I made the following changes and my code looked like this:
```c
int isprime(long long n) {
    if (n <= 1) {
        return 0;
    }
    for (long long i = 2; i * i <= n; i++) { 
        if (n % i == 0) { 
            return 0;
        }
    }
    return 1;
}
```
To be more specific, we start checking the numbers from the first prime, number `2` and we finish when `i` is larger from the square root of the given number `n`, or when the square of `i` is larger from the given number `n`. In addition, we remove the counter because when the given number `n` is divided with some of the numbers that `i` becomes, then is not prime.

Now, let's talk about the fuction `gcd`.  
```c
long long gcd(long long num0, long long num1) {
    while (num1 != 0) {
        long long temp = num1;
        num1 = num0 % num1;
        num0 = temp;
    }
    return num0;
}
```
The loop continues to run until the second number become zero. We use an additional variable so as to keep the second number and then to move the value into the fisrt number's variable. After, in the variable of the second number we keep the result of the remainder of the division between the fisrt and the second number.The loop continues to run until the second number becomes zero (the remainder of the division equals to zero). In other words, when the second number divides the fisrt one ( (number1 | number2) <=> (number2 mod number1 = 0) ). Finally, the function returns the value of the first variable which is the requested GCD of the numbers given in the beginning, because we lastly found a common divisor of both numbers that is actually the bigger one.

With almost the same philosophy runs and this version of the function:
```c
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}
```
The only difference is that this fuction is writen in one line but also it calls it self again and again (recursive case) until to find the GCD. So, the base case is when the remainder of the two number equals to zero. Although the recursive version, is more understandable and sorter, the repetitive version is more efficient from the aspect of complexity (more efficient as it concerns execution speed and memory usage).

The next fuction is going to use the `gcd` fuction, that's the reason we add it in the program. So, we want to make a fuction that check if two numbers are coprime.
```c
int iscoprime(long long a, long long b) {
    if (gcd(a, b) == 1) {
        return 1;
    }
    else {
        return 0;
    }
}   
```
In other words, when their greatest common divisor is `1`. Another sorter version (without any naticable difference) followed:
```c
int iscoprime(long long a, long long b) {
    return (gcd(a, b) == 1);
}
```
The last fuction that our program use is the totient function or Euler's function ϕ : N → N.
```c
int totientfunction(long long n) {
    int count = 0;
    long long i;
    for (i = 1; i < n; i++) {
        if (iscoprime(i, n)) {
            count++; 
        }
    }
    return count;
}
```
This one accepts a natural number `n` and returns the number of natural numbers that are less than `n` and comprime with `n`. In the above implementation, we use a counter in order to count how many coprimes of `n` exists between the number `1` and `n - 1`. However, when I tried to run this fuction inside my program, my reasults weren't matched with expected ones. Maybe, 'cause of the overflow again or a computational reason. That's why I used the following fact from the definition of this fuction: 

*The function ϕ has the multiplicative property, i.e. for every two natural numbers a, b with gcd(a, b) = 1 it holds that
ϕ(a · b) = ϕ(a) · ϕ(b). Also, if the number a is prime, then ϕ(a) = a−1.*

So, this code arose:
```c
long long totientfunction(long long p, long long q) {
    return (p - 1) * (q - 1); 
}
```
We know that numbers `p` and `q` are prime from the specifications of the problem. Moreover, because ***Ν = p · q*** we have the following expression: ***ϕ(Ν) = φ(p · q) = ϕ(p) · ϕ(q) = (p - 1) · (q - 1)***.

The last problem that I faced was this one with the handling of the first argument (the string). In the beginning I tried to enter into a `char` variable the whole `argv[1]` but without any result because something like this: 
```c
char op = argv[1];
```
is not valid in C. After some research I realized that I could use a array of characters
```c
char op[strlen(argv[1]) + 1];  
strcpy(op, argv[1]);            
```
 or even a pointer to character that points to the fisrt letter of the string (the first argument, `argv[1]`).
```c
char *op = argv[1];
```

Although, if we use a array of character we should keep in mind to initialize it either with `malloc()` or with the fuction `strlen()` that is included in the `string.h` library. The fuction `strlen()` calculates the length of the string (the number of characters that contains the string without the `NULL` byte/ `\0`). We add `1` in the size of the array because we also want to include the terminating character `\0`. Then, with the fuction `strcpy()` we copy the content of `argv[1]` to the array `op`. 

The next difficult part was the check if the first argument was correct, the condition with character comparison. If, we choose to put the string, the fisrt argument, into an array of characters, or even to use a pointer that points to the fisrt character of the string, then we should definitely avoid this condition:
 ```c
(op != "enc" && op != "dec") 
```
because we will arrive at wrong results. So, we should use the fuction `strcmp()` which compaires each character of the first string with the correspondings of the second one. The syntax will look like this:
```c
(strcmp(op, "enc") != 0 && strcmp(op, "dec") != 0)
``` 
If we don't use an array or a pointer for the string manipulation, then we can also use the below solution:
```c
(strncmp(argv[1], "enc", 3) != 0 && strncmp(argv[1], "dec", 3) != 0)
```
although we should not forget to add the size of the string, because the fuction `strncmp()` needs also the size of the compairing string. In this example the fuction compares the first 3 characters of `argv[1]` to `"enc"`, and similarly for `"dec"`.

On the ckeckings, in the body of `main`, when a condition (any given specification) is false, then the program prints a corresponding informative message, while `main` return `1`, the program terminates with exit code `1`.


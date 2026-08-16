# Euclidean Algorithm - Greatest Common Divisor (GCD)

## Table of Contents
- [Description](#description)
- [Build And Dependencies](#build-and-dependencies)
- [Usage](#usage)
- [Demo](#demo)
- [Technical Details](#technical-details)

## Description

This program automatically and efficiently calculates the greatest common divisor of two integers numbers using Euclid's recursive algorithm.

## Build And Dependencies

In order to run the project you will need the necessary tools: (1) `gcc` and (2) `libgcc-multilib` so as to compile it in 32-bits systems.
In order to install them in Ubuntu system, you run:
```ssh
apt-get install gcc gcc-multilib
```

In order to compile the project, you run:

```ssh
gcc -O3 -Wall -Wextra -Werror -pedantic -o gcd gcd.c
```
## Usage

* In order to run the project, we run it with two arguments in command line as the following:
```
$ ./gcd <num1> <num2>
```
* The arguments must be two integers in decimal
system. If the program is executed with arguments that do not follow the above specifications, it should print a corresponding message and return with exit code 1.


* All parameters must be in the range [−10^18, 10^18]. In case it is given zero (0) your program will return with an exit code of 1.

## Demo

3 examples of running the program follow

```ssh
$ ./gcd
Usage: ./gcd <num1> <num2>
$ echo $?
1
$ ./gcd -525 69
gcd(-525,69) = 3
$ echo $?
0
$ time ./gcd 987654321012345678 123456789012345678
gcd(987654321012345678,123456789012345678) = 54

real    0m0,011s
user    0m0,009s
sys     0m0,003s
```

## Technical Details

I prefered to use recursion in the function `gcd` in order to be more close to the [real type of the fuction](https://en.wikipedia.org/wiki/Greatest_common_divisor).

```c
long long gcd (long long num0, long long num1) {
    if (!(num0 % num1)) {
        return num1;
    }
    else {
        return gcd (num1, num0 % num1);
    } 

}
```
However, if we are looking for something more time efficient, we can use this version with the repetition.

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
The loop continues to run until the second number become zero. We use an additional variable so as to keep the second number and then to move the value into the fisrt number's variable. After, in the variable of the second number we keep the result of the remainder of the division between the first and the second number.The loop continues to run until the second number becomes zero (the remainder of the division equals to zero). In other words, when the second number divides the fisrt one ( (number1 | number2) <=> (number2 mod number1 = 0) ). Finally, the function returns the value of the first variable which is the requested GCD of the numbers given in the beginning, because we lastly found a common divisor of both numbers that is actually the bigger one.

With almost the same philosophy runs and my actaully function. The only difference is that this fuction calls it self again and again (recursive case) until to find the GCD. So, the base case is when the remainder of the two number equals to zero. 

Another important part is the one that we check if the numbers given are negative. We should not forget this control, because otherwise we will get wrong results (negative numbers as a result and we don't want this case). And from a programatistic view the operand `%` (in other words `mod`) is working with positive numbers. So, with this method we avoid some possible errors. The code with the `if` selection follows.

```c
if (num0 < 0) {
    num0 *= -1;
}
if (num1 < 0) {
    num1 *= -1;
}    
```
Another problem that I faced was with the fuction `atoi`. As I realized after some times running the program, the results were completely wrong. After some hours, I realize that the numbers given were really big for the function `atoi`, because normally it return an integer. In the reality, `atoi` function converts a string (character array) representing a number into its corresponding `integer` value. But in this project we want a fuction that converts a string into  its corresponding `long long integer` value. So, after running in the command line the command:
```ssh
man atoi
```
I found this useful line writen down:
```ssh
long long atoll(const char *nptr);
```
After that I change the function `atoi` with the function `atoll`, because it was exactly what I was looking for.

Moreover, while thinking of the solution of the general `gcd` problem, I though that the `gcd` function should take two numbers that the fisrt one should be bigger than the second one, in order to have the expectedly results. For this reason, I made another function named `swap`, so as to swap the values of the variables if the second number given was bigger from the fisrt one. The function `swap` looked like this:
```c
long long swap(long long *px, long long *py) {
    long long temp;
    temp = *px;
    *px = *py;
    *py = temp; 
    return 0;
}
```
So, I added a call of this function inside the `main` function. Something like that:
```c
if (num1 > num0) {
        swap(&num0,&num1);
}
```
In this function, I used pointers in order to keep the value of the swapped variables and after the function ends. However, I tested the program without this addition and the results were exactly the same. That's why, finally, I decided to remove this function from my program as it was unnecessary and at the same time it was consuming data and memory from RAM, increasing the program execution time.

Another challenge for me was the input directly from the command line when you run the program with the characteristic symbols `./`. In order to make this true, I add some arguments in the `main` function.
```c
int main(int argc, char ** argv)
``` 
The fisrt argument is the total number of arguments given by the user plus the name of the program (e.g. `./gcd 18 42` there are three arguments). The second argument is a pointer that indicates to another pointer in character. We can also write the second argument as `char * argv[]` which means that is an array of pointers in character. In the body of `main` we check how many arguments are given from the command line with the follow control:
```c
 if (argc != 3) {
        printf("Usage: ./gcd <num0> <num1>\n");
        return 1;
}
```
In other words, if the arguments are more or less than three, then the user should run again the program with the right way as indicated. Then, we initialize two variables, our numbers we want to find the GCD with the help of the function `atoll`.
```c
long long num0 = atoll(argv[1]);
long long num1 = atoll(argv[2]);
``` 
To be more specific, the function `atoll` takes as an argument a string that include the argument number 1 (second on the row because the first one is always the name of the program) and converts it into a long long interger. The same process for the second number that we want to initialize. And of course, we should not forget to add the `<stdlib.h>` header file, for the function of `atoll`.

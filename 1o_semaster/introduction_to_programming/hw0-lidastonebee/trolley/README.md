# The Trolley Problem

## Table of Contents
- [Description](#description)
- [Build And Dependencies](#build-and-dependencies)
- [Usage](#usage)
- [Demo](#demo)
- [Technical Details](#technical-details)
- [Comments](#comments)

## Description

In the trolley problem, one of the dilemmas is: 'Should the trolley turn left or right?' A simplified version of the dilemma that should 
solve any self-propelled vehicle: it reaches an intersection and finds that the brakes don't work. The vehicle must turn left or right and each
choice has a cost. How will it choose and what will be the consequences of this choice? This moral problem has tyrannized generations and generations of philosophers. For the purposes of this exercise, this program solves repeated versions of the trolley problem as needed solve an autopilot in a self-propelled vehicle.
So, we ask the user to inform us of the cost of each of our choice if we go left or right.

## Build And Dependencies

In order to run the project you will need the necessary tools: (1) `gcc` and (2) `libgcc-multilib` so as to compile it in 32-bits systems.
In order to install them in Ubuntu system, you run:
```ssh
apt-get install gcc gcc-multilib
```

In order to compile the project, you run:

```ssh
gcc -O0 -m32 -Wall -Wextra -Werror -pedantic -o trolley trolley.c
```
## Usage

In order to run the project, we run it without arguments and all the input is through stdin:
```
$ ./trolley
Please enter the cost of going left: ... input goes here ...
(After entering the left cost, this message appears)
Please enter the cost of going right: ... input goes here ... 
```
In other words, the user enter the costs from the keyboard.

* The program read all the costs that user entered until End Of File (EOF).
* All the costs provided in this program are decimal integers in the range of: -10^18 -- 10^18.
* In every repetition of the problem, the program ask from the user to enter the costs for both choices: if it goes left or if it goes right. The program ask fisrt for the cost of the left choice and then of the right.
* The costs given by the user can be separated with space, tab or new line.
* For every two costs given, the program print the stdout either `Go left` or `Go right` - choosing always the choice with the less cost. If both of the choices have the same cost, the program print `Go left`.
* If the user enter EOF (Ctrl+D) rather than the fisrt cost, the program terminating with exit code 0.
* If entered any other input out of specifications (for example the user enter only the cost of the left choice), the program terminating with exit code 1.
*  The user can see how fast the program run with the following command:
```ssh
time ls -lR /usr/include > filelist
```
* If the user don't want to enter the input through keyboard can also choose to take input from a file (for example a file named `trolley.txt`) and only see the results on the screen. The results will be the time that program needs in order to complete the process. The user can also find how many times the trolley went left and right. An example can be something like that:
```ssh
$ time ./trolley < text/trolley.txt > output
real 0m0.082s
user 0m0.005s
sys 0m0.078s
$ grep -c "Go right" output
4995
$ grep -c "Go left" output
5005
```
[Here](https://github.com/progintro/data/blob/main/text/trolley.txt) is an indicative file to test it out!

## Demo

3 examples of running the program follow

```ssh
Please enter the cost of going left: 86
Please enter the cost of going right: 73
Go right.
Please enter the cost of going left: 4
Please enter the cost of going right: 4
Go left.
Please enter the cost of going left: 1000000000000000000000000
Invalid cost! The cost must be in the range of -10^18 to 10^18.
Please enter the cost of going left: 67
Please enter the cost of going right: (Ctrl+D)
```

## Technical Details

For the implementation I made the acceptance that the trolley will running forever 'till the user terminating with the End Of File or just entering an invalid input like a random letter or word.

For instance:

```c
input_right = scanf("%lld", &right);
          if (input_right != 1) {
            if (input_right == EOF) {
                printf("No right cost provided.\n");
            }
            return 1; 
          }
```
'Cause the procedure of the program is repetitive, I searched which loop was better for the situation. I finally chose the loop `while` because I realized that with this one was really easy to create an enternal loop (simply writing the number `1` so as the condition to be always TRUE).
```c
while (1) {
    ...
}
```
 I chose this method with the enternal loop because whenever I tried to write a composite condition, the program didn't recognize the condition and just printed the message `ERROR`(maybe because the condition was incorrect or too complicated).

 Another difficulty that I faced, was the input with `scanf`. To be more specific, when I typed something different from numbers the program crashed. After that I realized that I have made an aberrant termination error, because I have entered a character into an integer variable. 
 
 In addition, I added the data entry. Firstly, I have done this one inside a loop but without any progress. Then I tried it with the selection condition `if` but with all the costs in one command (as well a lot complicated). Then, I broke it in two smaller. The final part looks like this:

 ```c
 if (left < -1000000000000000000LL || left > 1000000000000000000LL) {
            printf("Invalid cost! The cost must be in the range of -10^18 to 10^18.\n");
            continue;
 ```
 Moreover, I use these numbers `-1000000000000000000LL` and `1000000000000000000LL` ending with `LL` in order to mark that these numbers were `long long integers`. I defined the variables `left` and `right` as `long long` because we wanted the range to be from -10^18 until 10^18. In other words, we wanted variables that can cover that need in order to avoid overflow (to have enough space, cells for the bits to fit the number).

 Another thing is that I used one `while` loop inside the first one because I wanted to check separately the validity of each cost (fisrt the left cost and then the right cost). When the condition was in the same `while` loop, the costs weren't independent. As a result, if the right cost was incorrect, the user should enter both costs from the beginning.  
## Comments

- A good advice if you want to make a successful program: 
First, you read again and again the presentation of the exercise so as to understand what the program should do. After, you split the problem into small different pieces, so as to create in your mind smaller problems with easier solutions.
# Predicting the Future - future

## Table of Contents
- [Description](#description)
- [Build And Dependencies](#build-and-dependencies)
- [Usage](#usage)
- [Demo](#demo)
- [Technical Details](#technical-details)

## Description

This program calculates the moving average for a series of data given from a file and display it as a prediction.

## Build And Dependencies

In order to run the project you will need the necessary tools: (1) `gcc` and (2) `libgcc-multilib` so as to compile it in 32-bits systems.
In order to install them in Ubuntu system, you run:
```ssh
apt-get install gcc gcc-multilib
```

In order to compile the project, you run:

```ssh
gcc -Os -Wall -Wextra -Werror -pedantic -o future future.c
```
## Usage

* In order to run the project, we run it with one or three arguments (the second and the third are optional) in command line as the following:
```
$ ./future <filename> [--window N (default: 50)]
```
* The first argument `<filename>` is the name of the file given with the data we want to calculate the moving average.

* Optionally, it can also take two other arguments in order to define the size of the `window` we want for
the moving average.  If no arguments is given for window's size, then the window must be of size `50`. If the
program is executed with arguments that do not follow the above predeletions, it must print a corresponding message and returns with exit code `1`.

* The data file will contain floating point numbers with up to
two precision digits.

* If the `window` is less than `1` or greater than the total number
data, the program should terminate with an error message like
in the examples. The message should be printed to the stderr of the program. The window size will not exceed `10^18`.



## Demo

Some examples of running the program follow

```ssh
$ ./future
Usage: ./future <filename> [--window N (default: 50)]
$  ./future values.txt --window 9
8.56
$ echo $?
0
$ ./future values.txt --window 1000000000000
Failed to allocate window memory
$ echo $?
1
$ ./future dow_jones.txt --window 8000
15447.33
```

## Technical Details

In this program we have to process data from a file given. That's why we use the data type `FILE` in order to manage the data inside the file.

```c
FILE *data_file = fopen(argv[1], "r");
    if (!data_file) {
        fprintf(stderr, "Failed to open file: %s\n", argv[1]);
        return 1;
    }
```
To be more precise, with the fuction `fopen` we open the given file with the parametre `"r"` that means `read`. In other words we want to read data from the file. So, we initialize a pointer of a `FILE` that controls the given file. If the file does not open properly (failed to open), then the program prints the corresponding message in the `stderr` and returns with exit code `1`. In order to print a message in the `stderr` we use the fuction `fprintf` which accepts 3 arguments. The first is the part of the output where the message is to be printed, the second is the message which we want to print in the screen and the third is the variables used in the part of the message and we want to print their value.

Ιn the sequel, we handle the second arguments that is the `--window`. With the fuction `strcmp` we check one by one the characters of the given string and if it the same as the expected one, we convert the third argument to a number and store it in the variable `window`. Otherwise, the program prints the corresponding message in the `stderr`, closes the file with the fuction `fclose` and returns with exit code `1`.


```c
if (argc == 4) {
        if (strcmp(argv[2], "--window") == 0) {
            window = atoll(argv[3]);
        } else {
            fprintf(stderr, "Invalid format for --window argument\n");
            fclose(data_file);
            return 1;
        }
    }
```
Then, we check if the `window` fulfills the conditions of the declaration (the size of the `window`). In this part, I define the `MAX_WINDOW_SIZE` with the value of `1000000000000000000LL` (double L for the signaling of `long long integer`) that means 10^18 (the maximum size of the `window`) to facilitate the management of the program.  

After that, before counting the elements contained in the file by traversing them, we dynamically allocate memory for an array of `double` that contains the numbers we want to calculate the moving average. This happening with the fuction `malloc`, which calculates the necessary memory from the needed variable (in this case the variable `window`) and the size of the variable we want to create with the `malloc`. When we dynamically allocate memory, we should always check if the memory space is free or not for this allocation. If is not, then the program prints the corresponding message in the `stderr`, closes the file with the fuction `fclose` and returns with exit code `1`.
```c
 double *window_data = malloc(window * sizeof(double));
    if (window_data == NULL) {
        fprintf(stderr, "Failed to allocate window memory\n");
        fclose(data_file);
        return 1;
    }
```

Then, we calculate the moving average. Before starting the process, we initialize 4 variables.

```c
long long index = 0;
double sum = 0;
double last_moving_average = 0;
double temp;
```
The `index` counts the total number of the data read, or in other words the how many numbers are given from the file. This type is `long long` because we want to have big range. The other variables are `double` because they number given can also be floating point with up to two precision digits. The `sum` calculates the sum of the numbers given from the end until the value of the `window`. The `last_moving_average` is variable for the final result, the moving average. The `temp` keeps temporary the number read from the file and then it is stored in the array `window_data`.

Now, let's explain the idea for the calculation of moving average.
```c
while (fscanf(data_file, "%lf", &temp) == 1) {
        
        if (index < window) {
            window_data[index] = temp;
            sum += temp;
            index++;
        } else {
            sum -= window_data[index % window];
            window_data[index % window] = temp;
            sum += temp;
            index++;
        }

        if (index >= window) {
            last_moving_average = sum / window;
        }
    }
```
The general idea is to have a array with as many positions as the `window` size. We fill the array with the data read from the file. When the array is full, we start adding data in the beginning of the array. And this process continues over and over again till we reach the last element of the file, the last number.


We start adding a `while` loop which will continue running while reading data from the file. Or in other words, when this condition `fscanf(data_file, "%lf", &temp)` is true. The fuction `fscanf`read data from a file given as first argument. Rather than that, it does the same work as `scanf`. Inside the loop, we check if the data read are less than the `window` size. If this is true, then we store the `temp` variable in the array `window_data` in the position in which the `index` shows. Then we add in the `sum` the number `temp` and we add by one the `index` because we count the number of data read. On the other hand, if the condition is fauls, then we remove from the `sum` first element stored in the `window_data` array, we add the new `temp` number in this position, we add in the `sum` the number `temp` and we add by one the `index`. With this operation `index % window` we can transfer in the beginning of the array fast and easy. Lastly, if the numbers read are bigger or equal to the `window` size, then we calculate the moving average with a simply division. The last moving average that calculated is the wanted one.

The last check we do in this program, is whenever the `window` size is bigger than the numbers read from the file.
```c
if (index < window) {
        fprintf(stderr, "Window too large!\n");
        free(window_data);
        fclose(data_file);
        return 1;
}
```
In this case we not only print a corresponding message but also `free` the memory we have allocated with `malloc` because we do not need it any more. And of course we close the file we have opened and we return `1`.

Finally, we print the moving average and we should not forget to `free` the memory we have allocated with `malloc`, to  close the file we have opened and to return `0`, if the program executed successfully. 








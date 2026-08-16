/* File: trolley.c */
/* Author: Amaryllis Papoutsa */
/* Description: Α simulation of trolley that decide in which side to turn so as to have the less cost. */

#include <stdio.h> /* In the specific program we use the function `scanf()` for the input and the function `printf()` for the output from the library `stdio.h`. */

int main() {
    
    long long left, right; /* The variables are long long integers because we want range -10^18 - 10^18 (The range of long long int is from -9223372036854775807 to 9223372036854775807.) */
    
    int input_left, input_right; /* These variables are used for the value of `scanf()` in each cost readed.*/
    
    while (1)  { /* The loop `while (1)` is always TRUE and it will never ends. In the fisrt loop `while (1)` the left cost is checking. */
    
        printf("Please enter the cost of going left: "); 
    
        input_left = scanf("%lld", &left);
    
        if (input_left != 1) { /* The condition `input_left != 1` is TRUE when the user enter something different rather than a number. */
    
            if (input_left == EOF) { /* If the user enter `Ctrl+D`, then the input is empty. The variable `input_left` will have the value -1. */
    
                printf("Terminating.\n");
    
            }
    
            break;  /* The command 'break' end the loop and the program continue with the commands afterwards. */
    
        }
    
        if (left < -1000000000000000000LL || left > 1000000000000000000LL) { /* If the user enter value that surpass the limits. */
    
            printf("Invalid cost! The cost must be in the range of -10^18 to 10^18.\n");
            
           continue; /* The command 'continue' transfers control to the program at the ending of the loop `while`, in other words the the repetition starts from the beginning ignoring the commands that follow the command `continue`. */

        }
        
        while (1) { /* A second loop `while` in order to check separately the value of right cost. */

          printf("Please enter the cost of going right: ");

          input_right = scanf("%lld", &right); /* '%lld' is the format specifier for the long long integer */

          if (input_right != 1) {

            if (input_right == EOF) {

                printf("No right cost provided.\n");

            }

            return 1; /* The program will return the number '1' as the presentation indicates, if the user enter any other character as the right cost and not a simple number. The command 'return' end the program at the specific line that appears, so it ignores all the commands that follow. */

          }

          if (right < -1000000000000000000LL || right > 1000000000000000000LL) { /* The symbol `LL` after the number indicated that this specific number is a long long integer. */

            printf("Invalid cost! The cost must be in the range of -10^18 to 10^18.\n");

            continue;

         }

          break;

        }

        /* In the next selection condition, we check which cost is smaller in order to have the less cost, the more efficient answer. If the left and the left cost are the same, then the program must print 'Go left'. */

        if (left < right) {

            printf("Go left.\n");

        } else if (left > right) {

            printf("Go right.\n");

        } else {

            printf("Go left.\n");

        }

    }

    return 0; /* The command `return 0` returns the value of the function when valued. The value returned by main is also the exit code of the program, i.e. the value indicating whether the program completed successfully or No. Running echo $? in a Linux shell we can see the value the program returned. Values ​​other than 0 mean that the program failed. */

}

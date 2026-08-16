/* File: future.c */
/* Author: Amaryllis Papoutsa */
/* Description: This program calculates the moving average for a series of data given from a file and display the result in the screen.*/

#include <stdio.h> /* Header file for the functions: printf, fprintf, fscanf, fopen, fclose. */
#include <stdlib.h> /* Header file for the function: atoll, free, malloc. */
#include <string.h> /* Header file for the function: strcmp. */


#define MAX_WINDOW_SIZE 1000000000000000000LL /* Define the maximum allowed window size as 10^18. */

int main(int argc, char **argv) {
    /* Check if the number of arguments is valid (must be 2 or 3). */
    if ((argc < 2) || (argc > 4)) {
        fprintf(stderr, "Usage: ./future <filename> [--window N (default: 50)]\n");
        return 1; /* Exit with error if incorrect number of arguments. */
    }

    /* Try to open the specified file for reading. */
    /* We use the special type FILE in order to manage files. */
    FILE *data_file = fopen(argv[1], "r"); /* "r" for read. */
    if (!data_file) {
        /* If file cannot be opened, print an error message and exit. */
        fprintf(stderr, "Failed to open file: %s\n", argv[1]);
        return 1;
    }

    long long window = 50; /* Initialize the window size with the default value (50). */
    if (argc == 4) {
        /* If the user provided the '--window' option, parse the window size. */
        if (strcmp(argv[2], "--window") == 0) { /* The two strings are equal. */
            window = atoll(argv[3]); /* Convert the window size argument to a long long integer. */
        } else {
            /* If the '--window' argument is formatted incorrectly, print an error and exit. */
            fprintf(stderr, "Invalid format for --window argument\n");
            fclose(data_file); /* Close the file before exiting. */
            return 1;
        }
    }

    /* Check if the window size is valid. */
    if (window < 1) {
        /* If the window size is less than 1, it's too small. */
        fprintf(stderr, "Window too small!\n");
        fclose(data_file); /* Close the file before exiting. */
        return 1;
    }
    if (window > MAX_WINDOW_SIZE) {
        /* If the window size exceeds the maximum allowed limit, it's too large. */
        fprintf(stderr, "Window size exceeds maximum limit of %lld!\n", MAX_WINDOW_SIZE);
        fclose(data_file); /* Close the file before exiting. */
        return 1;
    }

    /* Dynamically allocate memory for the window array to store the data points. */
    double *window_data = malloc(window * sizeof(double));
    if (window_data == NULL) {
        /* If memory allocation fails, print an error and exit. */
        fprintf(stderr, "Failed to allocate window memory\n");
        fclose(data_file); /* Close the file before exiting. */
        return 1;
    }

    long long index = 0; /* To keep track of the current index in the window. */
    double sum = 0; /* To store the sum of the values within the window. */
    double last_moving_average = 0; /* To store the last moving average calculated. */
    double temp; /* Temporary variable to store each data point from the file. */

    /* Read the data from the file and process it */
    while (fscanf(data_file, "%lf", &temp) == 1) {
        /* Add the new element to the window and remove the old one if the window is full */
        if (index < window) {
            /* If the window is not full yet, just add the new element to the window. */
            window_data[index] = temp;
            sum += temp; /* Update the sum with the new element. */
            index++; /* Increment the index. */
        } else {
            /* If the window is full, remove the oldest element and add the new one. */
            sum -= window_data[index % window]; /* Subtract the value that is leaving the window. */
            window_data[index % window] = temp; /* Replace the old element with the new one. */
            sum += temp; /* Add the new value to the sum. */
            index++; /* Increment the index. */
        }

        /* Once the window is full, we calculate the moving average. */
        if (index >= window) {
            last_moving_average = sum / window; /* Calculate the average for the current window. */
        }
    }

    /* Check if the window size is larger than the number of available data points. */
    if (index < window) {
        /* If we don't have enough data points to fill the window, print an error and exit. */
        fprintf(stderr, "Window too large!\n");
        free(window_data); /* Free the allocated memory. */
        fclose(data_file); /* Close the file before exiting. */
        return 1;
    }

    /* Print the last moving average, formatted to two decimal places. */
    printf("%.2lf\n", last_moving_average);

    /* Free the allocated memory for the window data. */
    free(window_data);

    /* Close the data file. */
    fclose(data_file);

    return 0; /* Exit the program successfully. */
}

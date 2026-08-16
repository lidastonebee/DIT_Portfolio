//LAB 4-7
# include <stdio.h>

int max_array(int *array, int n) {
    int max, i;
    max = array[0];
    for (i = 1; i < n; i++) {
        if (*(array + i) > max) {
            max = array[i];
        }
    }
    return max;
}

int min_array(int *array, int n) {
    int min, i;
    min = array[0];
    for (i = 1; i < n; i++) {
        if (*(array + i) < min) {
            min = array[i];
        }
    }
    return min;
}

int sum_array(int *array, int n) {
    int sum, i;
    sum = 0;
    for (i = 0; i < n; i++) {
        sum += array[i];
    }
    return sum;
}

int main () {
    int array[10], i, *pa, max, min, sum;
    double grade;
    for (i = 0; i < 10; i++) {
        printf("Please enter an number: \n");
        scanf("%d", &array[i]);
    }
    max = max_array(array, 10);
    min = min_array(array, 10);
    sum = sum_array(array, 10);
    grade = (double)(sum - max - min) / 8;
    printf("Sum: %d\n", sum);
    printf("Min: %d\n", min);
    printf("Max: %d\n", max);
    printf("Average: %.2f\n", grade);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
# define MEMORY_ERROR 222

int main(int argc, char *argv[]) {
    if (argc < 5) { 
        printf("Run the program again like this: ./legolas <goal> <candidate0> <candidate1> <candidate2> ... <candidateN> \n");
        return 1;
    }
    int n = argc - 2;
    int i, j, k, found = 0;
    long long int *candidates = malloc(n * sizeof(long long int));
    if (candidates == NULL) {
        return MEMORY_ERROR;
    }
    long long int goal = atoll(argv[1]);
    for (i = 0; i < n; i++) {
        candidates[i] = atoll(argv[i + 2]);
    }
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            for (k = j + 1; k < n; k++) {
                if ((candidates[i] + candidates[j] + candidates[k]) == goal) {
                    printf("Candidates combination found: %lld + %lld + %lld = %lld\n", candidates[i], candidates[j], candidates[k], goal);
                    found = 1;                   
                }
            }
        }
    }
    if (!found) {
        printf("No combination of candidates leads to %lld\n", goal);
    }
    free(candidates);        
    return 0;
}

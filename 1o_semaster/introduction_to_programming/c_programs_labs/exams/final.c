#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_dna_sequences (char *dna1, char *dna2) {
    while(1) {
    printf("Please enter two strings of DNA: \n");
    if (scanf("%s %s", dna1, dna2) == 2); {
        return;
    }
    
    }

}

void validate_dna_sequence(char *dna) {
    int i;
    for (i = 0; i < 1000; i++) {
        if (dna[i] != A && dna[i] != T && dna[i] != C && dna[i] != G && dna[i] != a && dna[i] != t && dna[i] != c && dna[i] != g ) {
            strcpy(dna[i], 'N');
        }

    }

}

void convert_to_uppercase(char *dna) {
    int i;
    for (i = 0; i < 1000; i++) {
        if (dna[i] >= 'a' && dna[i] <= 'z') {
            dna[i] = dna[i] - ('a' - 'A');

        }

    }


}

int get_dna_length(char *dna) {
    int size = strlen(dna);
    return size;

}

int count_differences(char *dna1, char *dna2) {
    int s1 = get_dna_length(dna1);
    int s2 = get_dna_length(dna2);
    int min = (s1 > s2) ? s1 ; s2;
    int i;
    int counter = 0;
    for (i = 0; i <= min; i++) {
        if (dna1[i] != dna2[i]) {
            count++;
        } 

    }
    // we also add the difference from the two strings
    return counter;


}

void find_difference_positions(char *dna1, char *dna2, int *positions, int *pos_count){


}

void print_line(char *line, int *counter) {
    printf("DNA sequence: '%s'\n", line);
    (*counter)++;
}









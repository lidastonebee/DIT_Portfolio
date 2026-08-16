#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_DNA_LENGTH 1000

// Συνάρτηση για να τυπώνει μια γραμμή και να αυξάνει τον μετρητή
void print_line(char *line, int *counter) {
    printf("Processed line: '%s'\n", line);  // Τυπώνει τη γραμμή
    (*counter)++;  // Αυξάνει τον μετρητή
}

// Διαβάζει τις DNA συμβολοσειρές από την είσοδο
void read_dna_sequences(char dna1[], char dna2[]) {
    printf("Enter the first DNA sequence: ");
    scanf("%s", dna1);
    printf("Enter the second DNA sequence: ");
    scanf("%s", dna2);
}

// Υπολογίζει το μήκος της συμβολοσειράς
int get_dna_length(char dna[]) {
    return strlen(dna);
}

// Ελέγχει αν η DNA αλυσίδα είναι έγκυρη και αντικαθιστά μη έγκυρους χαρακτήρες με 'N'
void validate_dna_sequence(char dna[]) {
    for (int i = 0; dna[i] != '\0'; i++) {
        if (dna[i] != 'A' && dna[i] != 'T' && dna[i] != 'C' && dna[i] != 'G' &&
            dna[i] != 'a' && dna[i] != 't' && dna[i] != 'c' && dna[i] != 'g') {
            dna[i] = 'N';
        }
    }
}

// Μετατρέπει όλους τους μικρούς χαρακτήρες σε κεφαλαίους
void convert_to_uppercase(char dna[]) {
    for (int i = 0; dna[i] != '\0'; i++) {
        if (dna[i] >= 'a' && dna[i] <= 'z') { // Ελέγχει αν είναι μικρό γράμμα
            dna[i] = dna[i] - ('a' - 'A');   // Μετατροπή σε κεφαλαίο
        }
    }
}

// Υπολογίζει τον αριθμό διαφορών μεταξύ δύο DNA συμβολοσειρών
int count_differences(char dna1[], char dna2[]) {
    int len1 = get_dna_length(dna1);
    int len2 = get_dna_length(dna2);
    int min_len = len1 < len2 ? len1 : len2;
    int differences = 0;

    for (int i = 0; i < min_len; i++) {
        if (dna1[i] != dna2[i]) {
            differences++;
        }
    }
    differences += abs(len1 - len2);
    return differences;
}

// Βρίσκει τις θέσεις των διαφορών μεταξύ δύο DNA συμβολοσειρών
void find_difference_positions(char dna1[], char dna2[], int positions[], int *pos_count) {
    int len1 = get_dna_length(dna1);
    int len2 = get_dna_length(dna2);
    int min_len = len1 < len2 ? len1 : len2;
    *pos_count = 0;

    for (int i = 0; i < min_len; i++) {
        if (dna1[i] != dna2[i]) {
            positions[(*pos_count)++] = i;
        }
    }

    for (int i = min_len; i < len1; i++) {
        positions[(*pos_count)++] = i;
    }

    for (int i = min_len; i < len2; i++) {
        positions[(*pos_count)++] = i;
    }
}

// Κύριο πρόγραμμα
int main() {
    char dna1[MAX_DNA_LENGTH];
    char dna2[MAX_DNA_LENGTH];
    int counter = 0;  // Μετρητής για τον αριθμό κλήσεων της print_line

    // Διαβάζουμε τις DNA αλυσίδες
    read_dna_sequences(dna1, dna2);

    // Έλεγχος εγκυρότητας και μετατροπή σε κεφαλαίους
    validate_dna_sequence(dna1);
    validate_dna_sequence(dna2);
    convert_to_uppercase(dna1);
    convert_to_uppercase(dna2);

    // Τύπωση των επικυρωμένων και μετατραπέντων DNA αλυσίδων
    printf("Validated and converted DNA sequences:\n");
    printf("DNA 1: %s\n", dna1);
    printf("DNA 2: %s\n", dna2);

    // Υπολογισμός διαφορών
    int differences = count_differences(dna1, dna2);
    printf("Number of differences: %d\n", differences);

    // Βρες θέσεις διαφορών
    int positions[MAX_DNA_LENGTH];
    int pos_count;
    find_difference_positions(dna1, dna2, positions, &pos_count);

    // Εκτύπωση θέσεων διαφορών
    printf("Positions of differences: ");
    for (int i = 0; i < pos_count; i++) {
        printf("%d ", positions[i]);
    }
    printf("\n");

    // Τύπωση των γραμμών (συμβολοσειρών) με τον μετρητή
    printf("Printing DNA sequences:\n");
    print_line(dna1, &counter);  // Κλήση της συνάρτησης print_line για το dna1
    print_line(dna2, &counter);  // Κλήση της συνάρτησης print_line για το dna2

    // Εμφανίζει πόσες φορές έγινε κλήση στη συνάρτηση print_line
    printf("The print_line function was called %d times.\n", counter);

    return 0;
}

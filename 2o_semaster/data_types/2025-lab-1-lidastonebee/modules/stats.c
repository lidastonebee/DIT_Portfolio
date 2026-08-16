// stats.c - Υλοποίηση του stats module

#include "stats.h"

int stats_find_min(int array[], int size) {
	int min = INT_MAX;          // "default" τιμή, μεγαλύτερη από όλες

	for(int i = 0; i < size; i++)
		if(array[i] < min)
			min = array[i];     // βρέθηκε νέο ελάχιστο
	
	return min;
}

int stats_find_max(int array[], int size) {
	int max = INT_MIN;			// "default" τιμή, μικρότερη από όλες

	for(int i = 0; i < size; i++)
		if(array[i] > max)
			max = array[i];		// βρέθηκε νέο μέγιστο
	
	return max;
}

// Επιστρέφει το μεγαλύτερο από τα a, b, όπου η σύγκριση γίνεται
// με βάση τη συνάρτηση compare.

Pointer generic_max(Pointer a, Pointer b, CompareFunc comp) {
    // Καλούμε την comp για να μας συγκρίνει τους αριθμούς, επιστρέφουμε a ή b ανάλογα
    if(comp(a, b) > 0)
        return a;
    else
        return b;
}

// Συγκρίνει 2 ακεραίους a, b

int compare_ints(Pointer a, Pointer b) {
    int* ia = a;
    int* ib = b;
    return *ia - *ib;       // αρνητικός, μηδέν ή θετικός, ανάλογα με τη διάταξη των a,b
}

// Συγκρίνει 2 συμβολοσειρές a, b

int compare_strings(Pointer a, Pointer b) {
	char* ia = a;
    char* ib = b;
	return strcmp(ia, ib);  
}
//////////////////////////////////////////////////////////////////
//
// Unit tests για τον ADT k-Priority.
// Οποιαδήποτε υλοποίηση οφείλει να περνάει όλα τα tests.
//
//////////////////////////////////////////////////////////////////

#include "acutest.h"			// Απλή βιβλιοθήκη για unit testing

#include "ADTKPQ.h"


// θέτει τα στοιχεία του πίνακα array  σε τυχαία σειρά
void shuffle(int* array[], int size) {
	for (int i = 0; i < size; i++) {
		int new_pos = i + rand() / (RAND_MAX / (size - i) + 1);
		int* temp = array[new_pos];
		array[new_pos] = array[i];
		array[i] = temp;
	}
}

// Επιστρέφει έναν ακέραιο σε νέα μνήμη με τιμή value
int* create_int(int value) {
	int* p = malloc(sizeof(int));
	*p = value;
	return p;
}

int compare_ints(Pointer a, Pointer b) {
	return *(int*)a - *(int*)b;
}

void simple_kpq_test(void) {
	KPQ kpqueue = kpq_create(compare_ints, 5, NULL);
	kpq_set_destroy_value(kpqueue, NULL);

	TEST_ASSERT(kpqueue != NULL);
	TEST_ASSERT(kpq_size(kpqueue) == 0);

	kpq_destroy(kpqueue);

	// Δημιουργούμε τα αρχικά στοιχεία
	int **values = malloc(8 * sizeof(int*));
    values[0] = create_int(0);
    values[1] = create_int(1);
    values[2] = create_int(2);
    values[3] = create_int(3);
    values[4] = create_int(4);
    values[5] = create_int(5);
    values[6] = create_int(6);
    values[7] = create_int(7);

	kpqueue = kpq_create(compare_ints, 5, free);
    for (int i = 0; i < 8; i++) {
        kpq_insert(kpqueue, values[i]);
    }
	TEST_ASSERT(kpqueue != NULL);
	TEST_ASSERT(kpq_size(kpqueue) == 8);

	TEST_ASSERT(*(int*)kpq_max(kpqueue) == 7);
    TEST_ASSERT(*(int*)kpq_k_th(kpqueue) == 3);

	kpq_remove_max(kpqueue);
	TEST_ASSERT(*(int*)kpq_max(kpqueue) == 6);
	TEST_ASSERT(*(int*)kpq_k_th(kpqueue) == 2);
	

    
	kpq_destroy(kpqueue);
	// Αποδεσμεύουμε τα στοιχεία
	free(values);
}	

void another_kpq_test(void) {
	// Τώρα το k = 5, αλλά εμείς θα εισάγουμε 3 στοιχεία
	KPQ kpqueue = kpq_create(compare_ints, 5, free);
	int *number1 = create_int(12);
	int *number2 = create_int(53);
	int *number3 = create_int(27);
	kpq_insert(kpqueue, number1);
	kpq_insert(kpqueue, number2);
	kpq_insert(kpqueue, number3);
	TEST_ASSERT(kpq_size(kpqueue) == 3);
	TEST_ASSERT(*(int*)kpq_max(kpqueue) == 53);
	// Το k-οστό στοιχείο είναι το 3ο μικρότερο
	// (εξαρτάται δηλαδή από το πόσα στοιχεία περιέχει dqueue)
	TEST_ASSERT(*(int*)kpq_k_th(kpqueue) == 12);  
	kpq_destroy(kpqueue);
}

// Λίστα με όλα τα tests προς εκτέλεση
TEST_LIST = {
	{ "kpq_basic_functions", simple_kpq_test },
	{ "kpq_not_full",       another_kpq_test },
	{ NULL, NULL } // τερματίζουμε τη λίστα με NULL
};

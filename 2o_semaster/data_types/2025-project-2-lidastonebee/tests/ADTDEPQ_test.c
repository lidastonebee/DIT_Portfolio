//////////////////////////////////////////////////////////////////
//
// Unit tests για τον ADT Double-Ended Priority Queue ή DEPQ.
// Οποιαδήποτε υλοποίηση οφείλει να περνάει όλα τα tests.
//
//////////////////////////////////////////////////////////////////

#include "acutest.h"			// Απλή βιβλιοθήκη για unit testing

#include "ADTDEPQ.h"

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

void simple_depq_test(void) {
	DEPQ depqueue = depq_create(compare_ints, NULL);
	depq_set_destroy_value(depqueue, NULL);

	TEST_ASSERT(depqueue != NULL);
	TEST_ASSERT(depq_size(depqueue) == 0);

	depq_destroy(depqueue);

	// Δημιουργούμε τα αρχικά στοιχεία
	int **values = malloc(4 * sizeof(int*));
    values[0] = create_int(0);
    values[1] = create_int(1);
    values[2] = create_int(2);
    values[3] = create_int(3);			

	depqueue = depq_create(compare_ints, free);
    for (int i = 0; i < 4; i++) {
        depq_insert(depqueue, values[i]);
    }
	TEST_ASSERT(depqueue != NULL);
	TEST_ASSERT(depq_size(depqueue) == 4);

	TEST_ASSERT(*(int*)depq_max(depqueue) == 3);
    TEST_ASSERT(*(int*)depq_min(depqueue) == 0);

    depq_remove_max(depqueue);
    TEST_ASSERT(depq_size(depqueue) == 3);
    TEST_ASSERT(*(int*)depq_max(depqueue) == 2);

    depq_remove_min(depqueue);
    TEST_ASSERT(depq_size(depqueue) == 2);
    TEST_ASSERT(*(int*)depq_min(depqueue) == 1);
    
	// Αποδέσμευση τιμών, εφόσον τις δημιοιουργήσαμε με malloc
    free(values);
	depq_destroy(depqueue);
}	


// Λίστα με όλα τα tests προς εκτέλεση
TEST_LIST = {
	{ "depq_test", simple_depq_test },
	{ NULL, NULL } // τερματίζουμε τη λίστα με NULL
};

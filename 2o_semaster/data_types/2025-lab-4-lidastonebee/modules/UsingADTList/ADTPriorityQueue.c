///////////////////////////////////////////////////////////
//
// Υλοποίηση του ADT Priority Queue μέσω ταξινομημένης λίστας.
//
///////////////////////////////////////////////////////////

#include <stdlib.h>
#include <assert.h>

#include "ADTPriorityQueue.h"
#include "ADTList.h"			// Η υλοποίηση του PriorityQueue χρησιμοποιεί List


// Ενα PriorityQueue είναι pointer σε αυτό το struct
struct priority_queue {
	List list;		// H λίστα στην οποία αποθηκεύουμε τα στοιχεία
	CompareFunc compare;	// Η διάταξη
	DestroyFunc destroy_value;	// Συνάρτηση που καταστρέφει ένα στοιχείο του λίστας.
};

// Βοηθητικές συναρτήσεις //////////////////////////////////////////////////////////////////

// // Βοηθητική συνάρτηση compare_pointer για qsort
// int compare_pointer(const void* a, const void* b) {
//     Pointer pa = *(const Pointer*)a;
//     Pointer pb = *(const Pointer*)b;
//     return pqueue->compare(pa, pb);
// }


// Αρχικοποιεί την ταξινομημένη λίστα από τα στοιχεία του vector values.

static void naive_initialize_list(PriorityQueue pqueue, Vector values) {
	// Απλά κάνουμε insert τα στοιχεία ένα ένα (όπως η naive_heapify).
	// int size = vector_size(values);
	// for (int i = 0; i < size; i++)
	// pqueue_insert(pqueue, vector_get_at(values, i));
	// Προαιρετικά: sort τα στοιχεία και εισαγωγή όλα μαζί (πιο αποδοτικό).
	int size = vector_size(values);

	// Φτιάχνουμε προσωρινό array από Pointer για ταξινόμηση
	Pointer* array = malloc(size * sizeof(Pointer));
	for (int i = 0; i < size; i++)
		array[i] = vector_get_at(values, i);

	// Στην περίπτωση που χρησιμοποιήσουμε qsort
	//qsort(array, size, sizeof(Pointer), compare_wrapper);
	
	// Ταξινόμηση του πίνακα με την μέθοδο της ταξινόμησης με εισαγωγή (insertion sort)
    for (int i = 1; i < size; i++) {
        Pointer key = array[i];
        int j = i - 1;

        // Μετακινούμε τα στοιχεία που είναι μεγαλύτερα από το 'key' μία θέση
		// πιο μπροστά
        while (j >= 0 && pqueue->compare(array[j], key) < 0) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }

	// Εισαγωγή των στοιχείων στη λίστα
	for (int i = 0; i < size; i++)
		list_insert_next(pqueue->list, list_last(pqueue->list), array[i]);

	free(array);
}

// Συναρτήσεις του ADTPriorityQueue ////////////////////////////////////////////////////////

PriorityQueue pqueue_create(CompareFunc compare, DestroyFunc destroy_value, Vector values) {
	assert(compare != NULL);	// LCOV_EXCL_LINE

	PriorityQueue pqueue = malloc(sizeof(*pqueue));
	pqueue->compare = compare;
	pqueue->destroy_value = destroy_value;


	// Για την κλήση της συνάρτησης destroy_value, την περνάμε απλά στη list_create
	// οπότε θα καλείται αυτόματα όταν το στοιχείο αφαιρεθεί από τη λίστα.
	pqueue->list = list_create(destroy_value);
	

	// Αν values != NULL, αρχικοποιούμε την ταξινομημένη λίστα.
	if (values != NULL)
		naive_initialize_list(pqueue, values);

	return pqueue;
}

int pqueue_size(PriorityQueue pqueue) {
	return list_size(pqueue->list);
}

Pointer pqueue_max(PriorityQueue pqueue) {
	return list_node_value(pqueue->list, list_first(pqueue->list));
}

void pqueue_insert(PriorityQueue pqueue, Pointer value) {

	int size = pqueue_size(pqueue);
	if (size == 0) {
		// Στην κενή λίστα, εισάγουμε το στοιχείο στην αρχή
		list_insert_next(pqueue->list, LIST_BOF, value);
		return;
	}
	// Διασχίζουμε τη λίστα προκειμένου να βρούμε τη θέση
	// που πρέπει να εισαχθεί το νέο στοιχείο
    ListNode prev_node = LIST_BOF;
    for (ListNode node = list_first(pqueue->list); node != LIST_EOF; node = list_next(pqueue->list, node)) {
        // Με βάση τη φθίνουσα διάταξη
        if (pqueue->compare(value, list_node_value(pqueue->list, node)) > 0) {
            list_insert_next(pqueue->list, prev_node, value);
            return;
        }
        prev_node = node;
    }

    // Εισάγουμε το στοιχείο στο τέλος της λίστας
	// εάν προηγουμένως δεν βρέθηκε μεγαλύτερο
    list_insert_next(pqueue->list, prev_node, value);

}

void pqueue_remove_max(PriorityQueue pqueue) {
	int size = pqueue_size(pqueue);
	assert(size != 0);		// LCOV_EXCL_LINE

	list_remove_next(pqueue->list, LIST_BOF);

}

DestroyFunc pqueue_set_destroy_value(PriorityQueue pqueue, DestroyFunc destroy_value) {
	// Απλά καλούμε την αντίστοιχη συνάρτηση της λίστας
	return list_set_destroy_value(pqueue->list, destroy_value);
}

void pqueue_destroy(PriorityQueue pqueue) {
	// Αντί να κάνουμε εμείς destroy τα στοιχεία, είναι απλούστερο να
	// προσθέσουμε τη destroy_value στη λίστα  ώστε να κληθεί κατά το list_destroy.
	list_set_destroy_value(pqueue->list, pqueue->destroy_value);
	list_destroy(pqueue->list);
	free(pqueue);

}
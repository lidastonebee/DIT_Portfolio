///////////////////////////////////////////////////////////
//
// Υλοποίηση του ADT Priority Queue μέσω του ADT Set
//
///////////////////////////////////////////////////////////

#include <stdlib.h>
#include <assert.h>

#include "ADTPriorityQueue.h"
#include "ADTSet.h"			// Η υλοποίηση του PriorityQueue χρησιμοποιεί Set


// Ενα PriorityQueue είναι pointer σε αυτό το struct
struct priority_queue {
	Set set;		// το Set στο οποίο αποθηκεύουμε τα στοιχεία
	CompareFunc compare;	// η συνάρτηση σύγκρισης
	DestroyFunc destroy_value;	// η συνάρτηση που καλείται σε κάθε αφαίρεση
};

// Συναρτήσεις του ADTPriorityQueue ////////////////////////////////////////////////////////

PriorityQueue pqueue_create(CompareFunc compare, DestroyFunc destroy_value, Vector values) {
	assert(compare != NULL);	// LCOV_EXCL_LINE

	PriorityQueue pqueue = malloc(sizeof(*pqueue));
	pqueue->compare = compare;
	pqueue->destroy_value = destroy_value;


	// Για την κλήση της συνάρτησης destroy_value, την περνάμε απλά στη set_create
	// οπότε θα καλείται αυτόματα όταν το στοιχείο αφαιρεθεί από το set.
	pqueue->set = set_create(compare, destroy_value);
	

	// Αν values != NULL, αρχικοποιούμε την ουρά προσθέτοντας στοιχεία.
	if (values != NULL) {
		int size = vector_size(values);
		for (int i = 0; i < size; i++){
		pqueue_insert(pqueue, vector_get_at(values, i));
		}
	}
	return pqueue;

}

// Για τις παρακάτω συναρτήσεις, χρησιμοποιούμε έτοιμες συναρτήσεις του ADT Set
// Απλά κάνουμε cast το SetNode σε PriorityQueueNode, όταν αυτό χρειάζεται


int pqueue_size(PriorityQueue pqueue) {
	return set_size(pqueue->set);
}

Pointer pqueue_max(PriorityQueue pqueue) {
	return set_node_value(pqueue->set, set_last(pqueue->set));
}

PriorityQueueNode pqueue_max_node(PriorityQueue pqueue) {
	return (PriorityQueueNode)set_last(pqueue->set);
	
}

PriorityQueueNode pqueue_insert(PriorityQueue pqueue, Pointer value) {
	set_insert(pqueue->set, value);
	return (PriorityQueueNode)set_find_node(pqueue->set, value);
}

void pqueue_remove(PriorityQueue pqueue, PriorityQueueNode node) {
	Pointer value = set_node_value(pqueue->set, (SetNode)node);
	set_remove(pqueue->set, value);

}

Pointer pqueue_node_value(PriorityQueue pqueue, PriorityQueueNode node) {
	return set_node_value(pqueue->set, (SetNode)node);
}

DestroyFunc pqueue_set_destroy_value(PriorityQueue pqueue, DestroyFunc destroy_value) {
	return set_set_destroy_value(pqueue->set, destroy_value);
}

void pqueue_destroy(PriorityQueue pqueue) {
	set_set_destroy_value(pqueue->set, pqueue->destroy_value);
	set_destroy(pqueue->set);
	free(pqueue);

}

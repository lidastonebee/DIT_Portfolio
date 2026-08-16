///////////////////////////////////////////////////////////
//
// Υλοποίηση του ADT Double-Ended Priority Queue ή DEPQ μέσω του ADT Set
//
///////////////////////////////////////////////////////////

#include <stdlib.h>
#include <assert.h>

#include "ADTDEPQ.h"
#include "ADTSet.h"			// Η υλοποίηση του Double-Ended Priority Queue ή DEPQ χρησιμοποιεί Set


// Ένα DEPQ είναι pointer σε αυτό το struct
struct depq {
	Set set;		// το Set στο οποίο αποθηκεύουμε τα στοιχεία
	CompareFunc compare;	// η συνάρτηση σύγκρισης
	DestroyFunc destroy_value;	// η συνάρτηση που καλείται σε κάθε αφαίρεση
};

// Συναρτήσεις του ADTDEPQ ////////////////////////////////////////////////////////

DEPQ depq_create(CompareFunc compare, DestroyFunc destroy_value) {
	assert(compare != NULL);	// LCOV_EXCL_LINE

	DEPQ depqueue = malloc(sizeof(*depqueue));
	depqueue->compare = compare;
	depqueue->destroy_value = destroy_value;


	// Για την κλήση της συνάρτησης destroy_value, την περνάμε απλά στη set_create
	// οπότε θα καλείται αυτόματα όταν το στοιχείο αφαιρεθεί από τo set.
	depqueue->set = set_create(compare, destroy_value);
	
	return depqueue;

}

// Ακριβώς στην ίδια λογική με το ADTPriorityQueue
// Χρησιμοποιούμε έτοιμες συναρτήσεις του ADT Set

int depq_size(DEPQ depqueue) {
	return set_size(depqueue->set);
}

Pointer depq_max(DEPQ depqueue) {
	return set_node_value(depqueue->set, set_last(depqueue->set));
}

Pointer depq_min(DEPQ depqueue) {
	return set_node_value(depqueue->set, set_first(depqueue->set));
}

void depq_insert(DEPQ depqueue, Pointer value) {
    set_insert(depqueue->set, value);
}

void depq_remove_max(DEPQ depqueue) {
    set_remove(depqueue->set, set_node_value(depqueue->set, set_last(depqueue->set)));
}

void depq_remove_min(DEPQ depqueue) {
    set_remove(depqueue->set, set_node_value(depqueue->set, set_first(depqueue->set)));
}

DestroyFunc depq_set_destroy_value(DEPQ depqueue, DestroyFunc destroy_value) {
	return set_set_destroy_value(depqueue->set, destroy_value);
}

void depq_destroy(DEPQ depqueue) {
	set_set_destroy_value(depqueue->set, depqueue->destroy_value);
	set_destroy(depqueue->set);
	free(depqueue);

}

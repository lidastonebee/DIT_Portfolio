///////////////////////////////////////////////////////////
//
// Υλοποίηση του ADT Double-Ended Priority Queue ή DEPQ μέσω του ADTPriorityQueue
//
///////////////////////////////////////////////////////////

#include <stdlib.h>
#include <assert.h>

#include "ADTDEPQ.h"
#include "ADTPriorityQueue.h"


// Ένα DEPQ είναι pointer σε αυτό το struct
struct depq {
	PriorityQueue pqueue1;	// το PriorityQueue στο οποίο αποθηκεύουμε τα στοιχεία
    PriorityQueue pqueue2;  // το PriorityQueue στο οποίο αποθηκεύουμε τα στοιχεία με αντίθετη σειρά διάταξη
	CompareFunc compare;	// η συνάρτηση σύγκρισης
	DestroyFunc destroy_value;	// η συνάρτηση που καλείται σε κάθε αφαίρεση
};

typedef struct deqnode {
    Pointer value;      // δείκτης στην τιμή του κόμβου
    PriorityQueueNode max_node;   // ο κόμβος με το μεγαλύτερο στοιχείο
    PriorityQueueNode min_node;   // ο κόμβος με το μικρότερο στοιχείο
} *DEPQNode;

// Δημιουργούμε μία καινούρια compare function προκειμένου
// να την χρησιμοποιήσουμε στις compare functions για την σύγκριση DEPQNode
// που στην πραγματικότητα είναι structs
static CompareFunc new_compare;

// compare function για την πρώτη ουρά προτεραιότητα με την κανονική διάταξη
static int pqueue1_compare(void* node1, void* node2) {
    DEPQNode first = (DEPQNode)node1;
    DEPQNode second = (DEPQNode)node2;
    return new_compare(first->value, second->value);
}

// compare function για την δεύτερη ουρά προτεραιότητα με την αντίθετη διάταξη
// (απλά επιστρέφουμε την new_compare με αντεστραμμένο πρόσημο)
static int pqueue2_compare(void* node1, void* node2) {
    DEPQNode first = (DEPQNode)node1;
    DEPQNode second = (DEPQNode)node2;
    return -new_compare(first->value, second->value);
}

// Συναρτήσεις του ADTDEPQ ////////////////////////////////////////////////////////

DEPQ depq_create(CompareFunc compare, DestroyFunc destroy_value) {
	assert(compare != NULL);	// LCOV_EXCL_LINE
    new_compare = compare;

	DEPQ depqueue = malloc(sizeof(*depqueue));
	depqueue->compare = compare;
	depqueue->destroy_value = destroy_value;
    depqueue->pqueue1 = pqueue_create(pqueue1_compare, NULL, NULL);
    depqueue->pqueue2 = pqueue_create(pqueue2_compare, NULL, NULL);
	
	return depqueue;

}

int depq_size(DEPQ depqueue) {
    // Είτε το μέγεθος της πρώτης είτε της δεύτερης
	return pqueue_size(depqueue->pqueue1);
}

Pointer depq_max(DEPQ depqueue) {
    // Μέγιστος κόμβος της πρώτης ουράς
    DEPQNode node = (DEPQNode)pqueue_max(depqueue->pqueue1);
    return node->value;
}

Pointer depq_min(DEPQ depqueue) {
    // Μέγιστος κόμβος της δεύτερης ουράς, αφού είναι η πρώτη αλλά αντεστραμμένη
	DEPQNode node = (DEPQNode)pqueue_max(depqueue->pqueue2);
    return node->value;
}

void depq_insert(DEPQ depqueue, Pointer value) {
    // Προσθέτουμε καινούριο στοιχείο, προσθέτοντας 
    // έναν κανούριο DEPQNode (ένα struct δηλαδή).
    // Ο μέγιστος κόμβος (max_node) θα είναι το τελευταίο στοιχείο 
    // που εισάχθηκε στην πρώτη ουρά
    // Ο ελάχιστος κόμβος (min_node) θα είναι το τελευταίο στοιχείο
    // που εισάχθηκε στην δεύτερη ουρά 
    DEPQNode temp = malloc(sizeof *temp);
    temp->value = value;
    temp->max_node = pqueue_insert(depqueue->pqueue1, temp);
    temp->min_node = pqueue_insert(depqueue->pqueue2, temp);
}

void depq_remove_max(DEPQ depqueue) {
    // Βρίσκουμε το μέγιστο στοιχείο της πρώτης ουράς
    PriorityQueueNode last_node = pqueue_max_node(depqueue->pqueue1);
    DEPQNode temp = (DEPQNode)pqueue_node_value(depqueue->pqueue1, last_node);
    // Το αφαιρούμε από την πρώτη
    pqueue_remove(depqueue->pqueue1, last_node);
    // Αλλά το ίδιο κάνουμε και από την δεύτερη, όμως αυτή τη φορά
    // θα αφαιρέσουμε το μικρότερο στοιχείο
    pqueue_remove(depqueue->pqueue2, temp->min_node);
    // Καταστρέφουμε την τιμή του κόμβου
    if (depqueue->destroy_value != NULL) {
        depqueue->destroy_value(temp->value);
    }
    // Και απελευθερώνουμε την μνήμη
    free(temp);
}

void depq_remove_min(DEPQ depqueue) {
    // Βρίσκουμε το μέγιστο στοιχείο της δεύτερης ουράς
    PriorityQueueNode last_node = pqueue_max_node(depqueue->pqueue2);
    DEPQNode temp = (DEPQNode)pqueue_node_value(depqueue->pqueue2, last_node);
    // Το αφαιρούμε από την δεύτερη
    pqueue_remove(depqueue->pqueue2, last_node);
    // Αλλά το ίδιο κάνουμε και από την πρώτη, όμως αυτή τη φορά
    // θα αφαιρέσουμε το μέγιστο στοιχείο
    pqueue_remove(depqueue->pqueue1, temp->max_node);
    // Καταστρέφουμε την τιμή του κόμβου
    if (depqueue->destroy_value != NULL) {
        depqueue->destroy_value(temp->value);
    }
    // Και απελευθερώνουμε την μνήμη
    free(temp);
}

DestroyFunc depq_set_destroy_value(DEPQ depqueue, DestroyFunc destroy_value) {
	DestroyFunc prev_destroy = depqueue->destroy_value;
    depqueue->destroy_value = destroy_value;
    return prev_destroy;
}

void depq_destroy(DEPQ depqueue) {
    // Αφαιρούμε ένα ένα όλα τα στοιχεία της ουράς
    // όσο υπάρχουν ακόμη στοιχεία
	while (depq_size(depqueue) > 0) {
        depq_remove_max(depqueue);
    }
    // Καταστρέφουμε τις δύο Priority Queues
    pqueue_destroy(depqueue->pqueue1);
    pqueue_destroy(depqueue->pqueue2);
    // Απελευθερώνουμε την μνήμη του depqueue
    free(depqueue);

}

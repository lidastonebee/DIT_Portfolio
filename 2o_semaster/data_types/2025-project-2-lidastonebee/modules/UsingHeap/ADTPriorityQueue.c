///////////////////////////////////////////////////////////
//
// Υλοποίηση του ADT Priority Queue μέσω σωρού.
//
///////////////////////////////////////////////////////////

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "ADTPriorityQueue.h"
#include "ADTVector.h"			// Η υλοποίηση του PriorityQueue χρησιμοποιεί Vector

// A node is just a pointer to an int holding the 1‐based index in the heap.
// Κάθε κόμβος PriorityQueueNode είναι ένας int pointer 
// που περιέχει τη θέση του αντίστοιχου στοιχείου στο vector values.
typedef int *Priority_Queue_Node;

// Ενα PriorityQueue είναι pointer σε αυτό το struct
struct priority_queue {
	Vector vector;				// Τα δεδομένα, σε Vector ώστε να έχουμε μεταβλητό μέγεθος χωρίς κόπο
	Vector nodes;				// Οι κόμβοι του σωρού
	CompareFunc compare;		// Η διάταξη
	DestroyFunc destroy_value;	// Συνάρτηση που καταστρέφει ένα στοιχείο του vector.
};


// Βοηθητικές συναρτήσεις ////////////////////////////////////////////////////////////////////////////

// Προσοχή: στην αναπαράσταση ενός complete binary tree με πίνακα, είναι βολικό τα ids των κόμβων να
// ξεκινάνε από το 1 (ρίζα), το οποίο απλοποιεί τις φόρμουλες για εύρεση πατέρα/παιδιών. Οι θέσεις
// ενός vector όμως ξεκινάνε από το 0. Θα μπορούσαμε απλά να αφήσουμε μία θέση κενή, αλλά δεν είναι ανάγκη,
// μπορούμε απλά να αφαιρούμε 1 όταν διαβάζουμε/γράφουμε στο vector. Για απλοποίηση του κώδικα, η
// πρόσβαση στα στοιχεία του vector γίνεται από τις παρακάτω 2 βοηθητικές συναρτήσεις.

// Επιστρέφει την τιμή του κόμβου node

static Pointer node_value(PriorityQueue pqueue, int node) {
	// τα node ids είναι 1-based, το node αποθηκεύεται στη θέση node - 1
	return vector_get_at(pqueue->vector, node - 1);
}

// Ανταλλάσει τις τιμές των κόμβων node1 και node2

static void node_swap(PriorityQueue pqueue, int node1, int node2) {
	// τα node ids είναι 1-based, το node αποθηκεύεται στη θέση node - 1
	Pointer value1 = node_value(pqueue, node1);
	Pointer value2 = node_value(pqueue, node2);
	vector_set_at(pqueue->vector, node1 - 1, value2);
	vector_set_at(pqueue->vector, node2 - 1, value1);

	// Ανταλλάσουμε τους δείκτες Priority_Queue_Node
    Priority_Queue_Node first_node = vector_get_at(pqueue->nodes, node1 - 1);
    Priority_Queue_Node second_node = vector_get_at(pqueue->nodes, node2 - 1);
    vector_set_at(pqueue->nodes, node1 - 1, second_node);
    vector_set_at(pqueue->nodes, node2 - 1, first_node);

    // Ενημερώνουμε το περιεχόμενο των δεικτών
    *first_node = node2;
    *second_node = node1;

}

// Αποκαθιστά την ιδιότητα του σωρού.
// Πριν: όλοι οι κόμβοι ικανοποιούν την ιδιότητα του σωρού, εκτός από
//       τον node που μπορεί να είναι _μεγαλύτερος_ από τον πατέρα του.
// Μετά: όλοι οι κόμβοι ικανοποιούν την ιδιότητα του σωρού.

static void bubble_up(PriorityQueue pqueue, int node) {
	// Αν φτάσαμε στη ρίζα, σταματάμε
	if (node == 1)
		return;

	int parent = node / 2;		// Ο πατέρας του κόμβου. Τα node ids είναι 1-based

	// Αν ο πατέρας έχει μικρότερη τιμή από τον κόμβο, swap και συνεχίζουμε αναδρομικά προς τα πάνω
	if (pqueue->compare(node_value(pqueue, parent), node_value(pqueue, node)) < 0) {
		node_swap(pqueue, parent, node);
		bubble_up(pqueue, parent);
	}
}

// Αποκαθιστά την ιδιότητα του σωρού.
// Πριν: όλοι οι κόμβοι ικανοποιούν την ιδιότητα του σωρού, εκτός από τον
//       node που μπορεί να είναι _μικρότερος_ από κάποιο από τα παιδιά του.
// Μετά: όλοι οι κόμβοι ικανοποιούν την ιδιότητα του σωρού.

static void bubble_down(PriorityQueue pqueue, int node) {
	// βρίσκουμε τα παιδιά του κόμβου (αν δεν υπάρχουν σταματάμε)
	int left_child = 2 * node;
	int right_child = left_child + 1;

	int size = pqueue_size(pqueue);
	if (left_child > size)
		return;

	// βρίσκουμε το μέγιστο από τα 2 παιδιά
	int max_child = left_child;
	if (right_child <= size && pqueue->compare(node_value(pqueue, left_child), node_value(pqueue, right_child)) < 0)
			max_child = right_child;

	// Αν ο κόμβος είναι μικρότερος από το μέγιστο παιδί, swap και συνεχίζουμε προς τα κάτω
	if (pqueue->compare(node_value(pqueue, node), node_value(pqueue, max_child)) < 0) {
		node_swap(pqueue, node, max_child);
		bubble_down(pqueue, max_child);
	}
}

// Αρχικοποιεί το σωρό από τα στοιχεία του vector values.

static void naive_heapify(PriorityQueue pqueue, Vector values) {
	// // Απλά κάνουμε insert τα στοιχεία ένα ένα.
	// int size = vector_size(values);
	// for (int i = 0; i < size; i++)
	// pqueue_insert(pqueue, vector_get_at(values, i));
		
	// Εισάγουμε όλα τα στοιχεία του vector στο priority queue 
    int size = vector_size(values);
    for (int i = 0; i < size; i++) {
        Pointer value = vector_get_at(values, i);
        vector_insert_last(pqueue->vector, value);
		// Δηιμουργούμε τους δεικτές ξεκινώντας από τη θέση 1
        Priority_Queue_Node node = malloc(sizeof *node);
        *node = i + 1;
        vector_insert_last(pqueue->nodes, node);
    }

    // Κάνουμε bubble_down ξεκινώντας από τον κόμβο n / 2 και φτάνοντας στον 1ο
    for (int i = size / 2; i >= 1; i--) {
        bubble_down(pqueue, i);
    }
}


// Συναρτήσεις του ADTPriorityQueue //////////////////////////////////////////////////

PriorityQueue pqueue_create(CompareFunc compare, DestroyFunc destroy_value, Vector values) {
	assert(compare != NULL);	// LCOV_EXCL_LINE

	PriorityQueue pqueue = malloc(sizeof(*pqueue));
	pqueue->compare = compare;
	pqueue->destroy_value = destroy_value;

	// Δημιουργία του vector που αποθηκεύει τα στοιχεία.
	// ΠΡΟΣΟΧΗ: ΔΕΝ περνάμε την destroy_value στο vector!
	// Αν την περάσουμε θα καλείται όταν κάνουμε swap 2 στοιχεία, το οποίο δεν το επιθυμούμε.
	pqueue->vector = vector_create(0, NULL);

	pqueue->nodes = vector_create(0, NULL);

	// Αν values != NULL, αρχικοποιούμε το σωρό.
	if (values != NULL) {
		naive_heapify(pqueue, values);
	}
	return pqueue;
}

int pqueue_size(PriorityQueue pqueue) {
	return vector_size(pqueue->vector);
}

Pointer pqueue_max(PriorityQueue pqueue) {
	// Επιστρέφουμε τη ρίζα
	return node_value(pqueue, 1);		
}

PriorityQueueNode pqueue_max_node(PriorityQueue pqueue){
    return vector_get_at(pqueue->nodes, 0);
}


PriorityQueueNode pqueue_insert(PriorityQueue pqueue, Pointer value) {
	// Προσθέτουμε την τιμή στο τέλος το σωρού
	vector_insert_last(pqueue->vector, value);
	int size = pqueue_size(pqueue);
    Priority_Queue_Node node = malloc(sizeof *node);
    *node = size;
	// Εισάγουμε και τον κόμβο 
    vector_insert_last(pqueue->nodes, node);

	// Ολοι οι κόμβοι ικανοποιούν την ιδιότητα του σωρού εκτός από τον τελευταίο, που μπορεί να είναι
	// μεγαλύτερος από τον πατέρα του. Αρα μπορούμε να επαναφέρουμε την ιδιότητα του σωρού καλώντας
	// τη bubble_up γα τον τελευταίο κόμβο (του οποίου το 1-based id ισούται με το νέο μέγεθος του σωρού).
    bubble_up(pqueue, size);
    return (PriorityQueueNode)node;

 	
}



void pqueue_remove(PriorityQueue pqueue, PriorityQueueNode node) {
	int position = *(int*)node;
	int last_node = pqueue_size(pqueue);
	assert(last_node != 0);		// LCOV_EXCL_LINE

	// Κρατάμε την τιμή του κόμβου που αφαιρούμε
	Pointer temp = node_value(pqueue, position);

	// Αντικαθιστούμε τον πρώτο κόμβο με τον τελευταίο και αφαιρούμε τον τελευταίο
	if (position!= last_node) {
		node_swap(pqueue, position, last_node);
	}	
	vector_remove_last(pqueue->vector);
	// Αφαιρούμε και απελευθερούμε τον δείκτη του τελευταίο κόμβο
    Priority_Queue_Node removed = vector_get_at(pqueue->nodes, last_node - 1);
    vector_remove_last(pqueue->nodes);
    free(removed);

 	// Ολοι οι κόμβοι ικανοποιούν την ιδιότητα του σωρού εκτός από τη νέα ρίζα
 	// που μπορεί να είναι μικρότερη από κάποιο παιδί της. Αρα μπορούμε να
 	// επαναφέρουμε την ιδιότητα του σωρού καλώντας τη bubble_down για τη ρίζα.
	if (position <= last_node - 1)
		bubble_down(pqueue, position);

	// Καταστρέφουμε την τιμή που αφαιρείται
	if (pqueue->destroy_value != NULL) {
		pqueue->destroy_value(temp);
	}	

}


Pointer pqueue_node_value(PriorityQueue pqueue, PriorityQueueNode node) {
    return node_value(pqueue, *(int*)node);
}


DestroyFunc pqueue_set_destroy_value(PriorityQueue pqueue, DestroyFunc destroy_value) {
	DestroyFunc prev_destroy = pqueue->destroy_value;
	pqueue->destroy_value = destroy_value;
	return prev_destroy;
}

void pqueue_destroy(PriorityQueue pqueue) {
	// Αντί να κάνουμε εμείς destroy τα στοιχεία, είναι απλούστερο να
	// προσθέσουμε τη destroy_value στο vector ώστε να κληθεί κατά το vector_destroy.
	vector_set_destroy_value(pqueue->vector, pqueue->destroy_value);
	vector_destroy(pqueue->vector);
	// Απελευθερώνουμε όλους τουε δείκτες Priority_Queue_Node
    int n = vector_size(pqueue->nodes);
    for (int i = 0; i < n; i++) {
        free(vector_get_at(pqueue->nodes, i));
    }
	vector_destroy(pqueue->nodes);

	free(pqueue);
}
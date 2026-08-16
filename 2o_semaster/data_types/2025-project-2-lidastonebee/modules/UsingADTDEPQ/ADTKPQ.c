///////////////////////////////////////////////////////////
//
// Υλοποίηση του ADT k-Priority μέσω των ADT Double-Ended Priority Queue και του ADT Priority Queue
//
///////////////////////////////////////////////////////////

#include <stdlib.h>
#include <assert.h>

#include "ADTKPQ.h"
#include "ADTDEPQ.h"
#include "ADTPriorityQueue.h"


// Ένα KPQ είναι pointer σε αυτό το struct
struct kpq {
  DEPQ depqueue;	// το DEPQ στο οποίο αποθηκεύουμε τα στοιχεία k μεγαλύτερα στοιχεία
  int k;		// το k σηματοδοτεί πόσα στοιχεία θέλουμε στο DEPQ, έτσι ώστε να εντοπίζουμε άμεσα το k-οστο μεγαλύτερο
	PriorityQueue pqueue;	// η PriorityQueue που χρησιμοποιούμε για να αποθηκεύσουμε τα υπόλοιπα στοιχεία
	CompareFunc compare;	// η συνάρτηση σύγκρισης
	DestroyFunc destroy_value;	// η συνάρτηση που καλείται σε κάθε αφαίρεση
};

// Συναρτήσεις του ADTKPQ ////////////////////////////////////////////////////////

KPQ kpq_create(CompareFunc compare, int k, DestroyFunc destroy_value) {
	assert(compare != NULL);	// LCOV_EXCL_LINE

	KPQ kpqueue = malloc(sizeof(*kpqueue));
	kpqueue->compare = compare;
	kpqueue->destroy_value = destroy_value;


	// Για την κλήση της συνάρτησης destroy_value, την περνάμε απλά στη depq_create
	// και την pqueue_create αντίστοιχα οπότε θα καλείται αυτόματα 
  // όταν κάποιο στοιχείο αφαιρεθεί.
    kpqueue->depqueue = depq_create(compare, destroy_value);
    kpqueue->k = k;
    kpqueue->pqueue = pqueue_create(compare, destroy_value, NULL);
	
	
	return kpqueue;

}

// Παρακάτω χρησιμοποιούμε έτοιμες συναρτήσεις του ADTDEPQ και του ADTPriorityQueue

int kpq_size(KPQ kpqueue) {
  // Το συνολικό μέγεθος ισούται με το άθροισμα των μεγεθών των δύο ουρών
  return depq_size(kpqueue->depqueue) + pqueue_size(kpqueue->pqueue);
}

Pointer kpq_max(KPQ kpqueue) {
  // Μέγιστο στοιχείο της depqueue
  return depq_max(kpqueue->depqueue);
}

Pointer kpq_k_th(KPQ kpqueue) { 
  // Μικρότερο στοιχείο της depqueue
  return depq_min(kpqueue->depqueue);   
}

void kpq_insert(KPQ kpqueue, Pointer value) {
  // Προσθέτουμε απλά το στοιχείο στο DEPQ στην περίπτωση που επαρκεί το μέγεθος
  if (depq_size(kpqueue->depqueue) < kpqueue->k) {
    depq_insert(kpqueue->depqueue, value);
  }
  else {
    // Προσθέτουμε το στοιχείο στο DEPQ,
    // αφαιρούμε το μικρότερο και το προσθέτουμε στο PQ
    depq_insert(kpqueue->depqueue, value);
    Pointer min_element = depq_min(kpqueue->depqueue);

    // Κάνουμε την καινούρια προσθήκη αλλά κανονίζουμε 
    // να μην αποδεσμευθεί το στοιχείο που αφαιρέθηκε 
    // από το DEPQ, ώστε να μην έχουμε double free
    DestroyFunc prev_destroy = depq_set_destroy_value(kpqueue->depqueue, NULL);
    depq_remove_min(kpqueue->depqueue);
    depq_set_destroy_value(kpqueue->depqueue, prev_destroy);
    pqueue_insert(kpqueue->pqueue, min_element);
  }
}

void kpq_remove_max(KPQ kpqueue) {
  // Αφαιρούμε το μεγαλύτερο στοιχείο του DEPQ
  depq_remove_max(kpqueue->depqueue);

  // Αν το PQ δεν είναι κενό αφαιρούμε το μεγαλύτερο στοιχείο και το προσθέτουμε στο DEPQ
  if (pqueue_size(kpqueue->pqueue) > 0) {
    PriorityQueueNode max_node = pqueue_max_node(kpqueue->pqueue);
    Pointer max_element = pqueue_max(kpqueue->pqueue);

    // Εφαρμόζουμε την ίδια λογική με την kpq_insert
    DestroyFunc prev_destroy = pqueue_set_destroy_value(kpqueue->pqueue, NULL);
    pqueue_remove(kpqueue->pqueue, max_node);
    pqueue_set_destroy_value(kpqueue->pqueue, prev_destroy);
    depq_insert(kpqueue->depqueue, max_element);
  }
}

// Καλούμε τις συναρτήσεις set_destroy_value των δύο διαφορετικών ουρών 
DestroyFunc kpq_set_destroy_value(KPQ kpqueue, DestroyFunc destroy_value) {
  DestroyFunc prev = kpqueue->destroy_value;
  kpqueue->destroy_value = destroy_value;
  depq_set_destroy_value(kpqueue->depqueue, destroy_value);
  pqueue_set_destroy_value(kpqueue->pqueue, destroy_value);
  return prev;
}

// Τις αποδεσμεύουμε μία μία
void kpq_destroy(KPQ kpqueue) {
  depq_set_destroy_value(kpqueue->depqueue, kpqueue->destroy_value);
  depq_destroy(kpqueue->depqueue);
  pqueue_set_destroy_value(kpqueue->pqueue, kpqueue->destroy_value);
  pqueue_destroy(kpqueue->pqueue);
  free(kpqueue);
}

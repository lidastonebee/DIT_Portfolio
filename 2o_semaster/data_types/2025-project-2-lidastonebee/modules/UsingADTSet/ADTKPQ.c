///////////////////////////////////////////////////////////
//
// Υλοποίηση του ADT k-Priority μέσω των ADT Set
//
///////////////////////////////////////////////////////////

#include <stdlib.h>
#include <assert.h>

#include "ADTKPQ.h"
#include "ADTSet.h"

// Ένα KPQ είναι pointer σε αυτό το struct
struct kpq {
    int k;
    Set first;    // Εδώ θα κρατάμε τα k μεγαλύτερα στοιχεία
    Set second;   // τα υπόλοιπα στοιχεία θα διατηρούνται σε ένα διαφορετικό set
    CompareFunc   compare;
    DestroyFunc   destroy_value;
};

// Συναρτήσεις του ADTKPQ ////////////////////////////////////////////////////////

KPQ kpq_create(CompareFunc compare, int k, DestroyFunc destroy_value) {
    assert(compare != NULL);	// LCOV_EXCL_LINE

    KPQ kpqueue = malloc(sizeof *kpqueue);
    kpqueue->k   = k;
    kpqueue->compare = compare;
    kpqueue->destroy_value = destroy_value;
    kpqueue->first  = set_create(compare, destroy_value);
    kpqueue->second = set_create(compare, destroy_value);
    return kpqueue;
}

// Η πλειοψηφία των συναρτήσεων κρατάει την ίδια λογική με την υλοποίηση μέσω DEPQ και Priority Queue

int kpq_size(KPQ kpqueue) {
    return set_size(kpqueue->first) + set_size(kpqueue->second);
}

Pointer kpq_max(KPQ kpqueue) {
    // Μέγιστο πρώτης ουράς
    return set_node_value(kpqueue->first, set_last(kpqueue->first));
}

Pointer kpq_k_th(KPQ kpqueue) {
    // Ελάχιστο πρώτης ουράς
    return set_node_value(kpqueue->first, set_first(kpqueue->first));
}

// Ίδια λογική με την υλοποίηση μέσω DEPQ και Priority Queue
// μόνο που χρησιμοποιούμε συναρτήσεις του ADT Set
void kpq_insert(KPQ kpqueue, Pointer value) {
    if (set_size(kpqueue->first) < kpqueue->k) {
        set_insert(kpqueue->first, value);
    } else {
        set_insert(kpqueue->first, value);
        DestroyFunc prev_destroy = set_set_destroy_value(kpqueue->first, NULL);
        Pointer last = set_node_value(kpqueue->first, set_first(kpqueue->first));
        set_remove(kpqueue->first, last);
        set_set_destroy_value(kpqueue->first, prev_destroy);
        set_insert(kpqueue->second, last);
    }
}

// Ίδια λογική με την υλοποίηση μέσω DEPQ και Priority Queue
// μόνο που χρησιμοποιούμε συναρτήσεις του ADT Set
void kpq_remove_max(KPQ kpqueue) {
    Pointer maximum1 = set_node_value(kpqueue->first, set_last(kpqueue->first));
    set_remove(kpqueue->first, maximum1);
    if (set_size(kpqueue->second) > 0) {
        DestroyFunc prev_destroy = set_set_destroy_value(kpqueue->second, NULL);
        Pointer maximum2 = set_node_value(kpqueue->second, set_last(kpqueue->second));
        set_remove(kpqueue->second, maximum2);
        set_set_destroy_value(kpqueue->second, prev_destroy);
        set_insert(kpqueue->first, maximum2);
    }
}

DestroyFunc kpq_set_destroy_value(KPQ kpqueue, DestroyFunc destroy_value) {
    DestroyFunc prev = kpqueue->destroy_value;
    kpqueue->destroy_value = destroy_value;
    set_set_destroy_value(kpqueue->first, destroy_value);
    set_set_destroy_value(kpqueue->second, destroy_value);
    return prev;
}

void kpq_destroy(KPQ kpqueue) {
    set_destroy(kpqueue->first);
    set_destroy(kpqueue->second);
    free(kpqueue);
}
#include <stdlib.h>
#include <stdio.h>

#include "ADTPriorityQueue.h"
#include "ADTSet.h"

 // Δεσμεύει μνήμη για έναν ακέραιο, αντιγράφει το value εκεί και επιστρέφει pointer

    int* create_int(int value) {
	    int* pointer = malloc(sizeof(int));		// δέσμευση μνήμης
	    *pointer = value;						// αντιγραφή του value στον νέο ακέραιο
	    return pointer;
    }

    int compare_ints(Pointer a, Pointer b) {
    int* ia = a;
    int* ib = b;
    return *ia - *ib;       // αρνητικός, μηδέν ή θετικός, ανάλογα με τη διάταξη των a,b
    }

int main() {

    // // Προς υλοποίηση

    PriorityQueue pq = pqueue_create(compare_ints, free, NULL);
    for (int i = 0; i < 20; i++) {
        pqueue_insert(pq, create_int(rand()));
    }

    for (int i = 0; i < 20; i++) {
        int* value = pqueue_max(pq);
        printf("value of PriorityQueue: %d\n", *value);
        pqueue_remove_max(pq);

    }

    pqueue_destroy(pq);
    
    Set set = set_create(compare_ints, free);   
    for (int i = 0; i < 20; i++) {
        set_insert(set, create_int(rand()));
    }

    for(SetNode node = set_first(set); node != SET_EOF;	node = set_next(set, node)) {
		int* value = set_node_value(set, node);
		printf("value of Set: %d\n", *value);
	}
    
    set_destroy(set);

    return 0;

}

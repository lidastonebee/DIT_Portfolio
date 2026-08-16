[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/tDpturHO)
![run-tests](../../workflows/run-tests/badge.svg)

## Δομές Δεδομένων και Τεχνικές Προγραμματισμού

### Κώδικας Εργαστηρίου 4

Εκφώνηση: https://k08.chatzi.org/labs/lab4/ 

#### Άσκηση 2. Υλοποίηση ADTPriorityQueue μέσω σωρού

##### Μη αποδοτική μέθοδος

Με την αρχική υλοποίηση, κάναμε insert τα στοιχεία του vector ένα ένα στο priority queue, χρησιμοποιώντας την συνάρτηση `pqueue_insert`. 

Η `pqueue_insert` με τη σειρά της εισάγει ένα στοιχείο στο τέλος του σωρού (heap) και στη συνέχεια καλεί την συνάρτηση `bubble_up` προκειμένου να επαναφέρουμε την ιδιότητα του σωρού.


Η `bubble_up` στην χειρότερη περίπτωση έχει πολυπλοκότητα O(log n) διότι μπορεί να χρειαστεί να διατρέξει όλο το ύψος του σωρού. Για n στοιχεία, η πολυπλοκότητα προκύπτει ως εξής:
O(log 1) + O(log 2) + O(log 3) + ... + O(log n).
Άρα καταλήγουμε στο O(n log n).

##### Αποδοτική μέθοδος

Με την δεύτερη μέθοδο, αρχικά εισάγουμε απευθείας όλα τα στοιχεία του vector στο priority queue και στη συνέχεια κάνουμε `bubble_down` από τους μισούς κάμβους και πάνω μέχρι να φτάσουμε στον πρώτο.


Εφόσον εισάγουμε απευθείας τα στοιχεία από το vector στο priority queue και κάθε εισαγωγεί απαιτεί Ο(1) ενώ έχουμε συνολικά n στοιχεία, η πολυπλοκότητα γίνεται  O(n).

Τώρα η `bubble_down` στην χειρότερη περίπτωση έχει πολυπλοκότητα O(log n) καθώς μπορεί να χρειαστεί να διατρέξει όλο το ύψος του σωρού. Βέβαια, δεν απαιτείται η πλήρη διάσχηση του ύψους για όλους τους κόμβους. Οι κόμβοι που βρίσκονται πιο κοντά στα φύλλα έχουν λιγότερα επίπαδα να διασχίσουν. Η συνολική πολυπλοκότητα υπολογίζεται από τα επίπεδα του σωρού, που στην χειρότερη περίπτωση μπορεί να είναι όσο οι συνολικοί κόμβοι του σωρού, δηλαδή Ο(n).


Συνολικά έχουμε:

Ο(n) + Ο(n) = Ο(2n) = Ο(n)

Άρα, η τελική πολυπλοκότητα είναι Ο(n).

#### Άσκηση 3. Υλοποίηση ADTPriorityQueue μέσω ταξινομημένης λίστας

##### Πολυπλοκότητες κάθε λειτουργίας και σύγκριση με εκείνες του σωρού

`pqueue_create`: η συγκεκριμένη λειτουργία καλεί στο εσωτερικό της την `naive_initialize_list`. Εάν υλοποιήσουμε την `naive_initialize_list` όπως κάναμε και στο `naive_heapify` εισάγοντας ένα ένα τα στοιχεία του vector, θα καλούμε πάλι την `pqueue_insert`. Εκείνη από την μεριά της θα τοποθετεί τα στοιχεία στη λίστα με τέτοιον τρόπο ώστε να παραμείνει ταξινομημένη. Έτσι, καλεί την `pqueue_size` με πολυπλοκότητα O(1). Ύστερα, μέσα στην συνάρτηση, θα χρειαστεί να κάνουμε εισαγωγή το καινούριο στοιχείο μέσω της `list_insert_next` με πολυπλοκότητα πάλι O(1). Βέβαια, θα χρειαστεί επίσης να διασχυστεί ολόκληρη η λίστα προκειμένου να εντοπιστεί το σωστό σημείο εισαγωγής έτσι ώστε να μην χαλάσει η διάταξη της λίστας. Έτσι, έχουμε πολυπλοκότητα Ο(n), καθώς στην χειρότερη περίπτωση θα χρειαστεί να διατρέξουμε όλη την λίστα με τους n κόμβους. Συνολικά, η `pqueue_insert` έχει πολυπλοκότητα Ο(1) + Ο(n) = Ο(n). Επειδή όμως θα κληθεί n φορές, όσες και τα στοιχεία του vector, τελικά η πολυπλοκότητα θα γίνει Ο(n^2).  


Τώρα, εάν χρησιμοποιήσουμε πιο αποδοτική μέθοδο, δηλαδή ταξινομώντας πρώτα τα στοιχεία του vector και μετά εισάγωντας τα στην λίστα, θα έχουμε την εξής πολυπλοκότητα: Ο(n) για την αντιγραφή των στοιχείων σε έναν πίνακα, Ο(n^2) για την ταξινόμηση, να τονίσουμε ότι με τον αλγόριθμο της quick sort η ταξινόμηση μπορεί να γίνει και σε Ο(nlogn), Ο(n) για την εισαγωγή n στοιχείων στο τέλος της λίστας όπου η κάθε εισαγωγή είναι Ο(1). Τελικά, η συνολική πολυπλοκότητα είναι Ο(nlogn).


Οι συναρτήσεις `pqueue_size`, `pqueue_max`, `pqueue_remove_max` και `pqueue_set_destroy_value` έχουν πολυπλοκότητα Ο(1), αφού χρησιμοποιούν έτοιμες συναρτήσεις υλοποιημένες από την `ADTList.c`.  Με την ίδια λογική και `pqueue_remove_max`, αφαιρεί το πρώτο στοιχείο της λίστας, εφόσον η λίστα είναι ταξινομημένη οπότε το μέγιστο στοιχείο βρίσκεται στην αρχή της λίστας (στην περίπτωση που είναι ταξινομημένη με φθίνουσα διάταξη), άρα έχει πολυπλοκότητα Ο(1). Τέλος η συνάρτηση `pqueue_destroy`, εφόσον καλεί στο εσωτερικό της την `list_set_destroy_value` που έχει πολυπλοκότητα Ο(1) και την `list_destroy` που έχει πολυπλοκότητα Ο(n) καθώς χρειάζεται να διατρέξει όλους τους n κόμβους προκειμένου να απελευθερώσει το περιεχόμενο τους. Άρα, η συνολική πολυπλοκότητα είναι Ο(n).


Συνεπώς, παρατηρούμε ότι στην πλειοψηφία οι συναρτήσεις της ουράς προτεραιότητας μέσω της χρήσης ταξινομημένης λίστας, είναι παρόμοιες σε πολυπλοκότητα σε σχέση με εκείνες που είναι υλοποιημένες μέσω της χρήσης σωρού. Η μόνη διαφορά είναι στην `pqueue_create` και την `pqueue_remove_max`. Όσον αφορά την πρώτη, στην υλοποίηση με τον σωρό έχει O(n) στην βέλτιστη περίπτωση, καθώς η `pqueue_create` καλεί στο εσωτερικό της την `naive_heapify`. Αντίστοιχα, στην υλοποίηση με την λίστα έχει O(nlogn) στην βέλτιστη περίπτωση, πάλι για τον ίδιο λόγο, δηλαδή διότι η `pqueue_create` καλεί στο εσωτερικό της την `naive_initialize_list`. Όσον αφορά την δεύτερη, στην υλοποίηση με τον σωρό έχει O(logn) στην βέλτιστη περίπτωση, καθώς αρχικά βρίσκουμε το μέγεθος της ουράς με την `pqueue_size`, Ο(1), μετά καταστρέφουμε το περιεχόμενο του κόμβου, Ο(1), ύστερα αντιμεταθέτουμε τον κόμβο της ρίζας (μέγιστου στοιχείου) με τον τελευταίο κόμβο με τη βοήθεια του `node_swap`, Ο(1), στην συνέχεια αφαιρούμε τον τελευταίο κόμβο με την έτοιμη `vector_remove_last`, Ο(1), και τέλος καλούμε την `bubble_down`, αποκαθηστώντας την ιδιότητα του σωρού και επειδή η `bubble_down` διασχίζει το ύψος του σωρού το οποίο ισούται με logn, όπου n ο αριθμός των στοιχείων του σωρού, και τελικά προκύπτει ότι η πολυπλοκότητα ισούται με Ο(logn). Άρα, η συνολική πολυπλοκότητα είναι: Ο(1) + Ο(1) + Ο(1) + Ο(1) + Ο(logn) = Ο(logn). Αντίστοιχα, στην υλοποίηση με την λίστα έχει O(1) στην βέλτιστη περίπτωση, εφόσον απλά αφαιρείται το πρώτο στοιχείο της λίστας με την έτοιμη `list_remove_next`.


Η συγκεκριμένη άσκηση υλοποιήθηκε με δεδομένο ότι το μέγιστο στοιχείο της ουράς προτεραιότητας βρίσκεται πάντα στην αρχή, δηλαδή με την περίπτωση της λίστας, φθίνουσα ταξινομημένη. Τώρα υπάρχει και μία διαφορετική προσέγγιση. Με άλλα λόγια το μέγιστο στοιχείο να βρίσκεται στο τέλος της ουράς προτεραιότητας, δηλαδή με την περίπτωση της λίστας, αύξουσα ταξινομημένη. Παρόλα αυτά, η μία από τις δύο μεθόδους είναι πιο αποδοτική (φθίνουσα διάταξη) για αυτό και κράτησα αυτή ως τελική υλοποίηση. Παρόλα αυτά, έχω παραθέσει και την άλλη υλοποίηση παρακάτω.


Περίπτωση μεγαλύτερων στοιχείων στο τέλος της λίστας (λιγότερο αποδοτική μέθοδος)
```c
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

// Αρχικοποιεί την ταξινομημένη λίστα από τα στοιχεία του vector values.

static void naive_initialize_list(PriorityQueue pqueue, Vector values) {
	// // Απλά κάνουμε insert τα στοιχεία ένα ένα (όπως η naive_heapify).
	// int size = vector_size(values);
	// for (int i = 0; i < size; i++)
	// 	pqueue_insert(pqueue, vector_get_at(values, i));
	// Προαιρετικά: sort τα στοιχεία και εισαγωγή όλα μαζί (πιο αποδοτικό).
	int size = vector_size(values);

    // Create a temporary array to hold the elements
    Pointer* array = malloc(size * sizeof(Pointer));
    for (int i = 0; i < size; i++) {
        array[i] = vector_get_at(values, i);
    }

    // Sort the array using Bubble Sort (or any other sorting algorithm)
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (pqueue->compare(array[j], array[j + 1]) > 0) {
                // Swap elements if they are out of order
                Pointer temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    // Insert the sorted elements into the list
    for (int i = 0; i < size; i++) {
        list_insert_next(pqueue->list, list_last(pqueue->list), array[i]);
    }

    // Free the temporary array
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
	return list_node_value(pqueue->list, list_last(pqueue->list));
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
        // Με βάση την αύξουσα διάταξη
        if (pqueue->compare(value, list_node_value(pqueue->list, node)) < 0) {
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

	// Χρειάζεται να βρούμε τον προηγούμενο κόμβο
	// προτού διαγράψουμε αυτόν που θέλουμε
	// Άρα απαιτήται μία επιπλέον διάσχιση της λίστας
	// αυξάνοντας την πολυπλοκότητα σε Ο(n)
	ListNode prev_node = LIST_BOF;
	ListNode node = list_first(pqueue->list);
	while (node != list_last(pqueue->list)) {
		prev_node = node;
		node = list_next(pqueue->list, node);

	}
	list_remove_next(pqueue->list, prev_node);
	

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
```

#include <stdlib.h>
#include <stdio.h>

#include "ADTList.h"

// Δεσμεύει μνήμη για έναν ακέραιο, αντιγράφει το value εκεί και επιστρέφει pointer

int* create_int(int value) {
	int* pointer = malloc(sizeof(int));		// δέσμευση μνήμης
	*pointer = value;						// αντιγραφή του value στον νέο ακέραιο
	return pointer;
}

int main() {
	List list = list_create(free);

	// προσθήκη των αριθμών από το 0 έως 9 στη λίστα
	for (int i = 0; i < 10; i++)
		list_insert_next(list, list_last(list), create_int(i));

	// εκτύπωση των περιεχομένων της λίστας
	//
	// ListNode  node = list_next(list, list_first(list));
	// for (int i = 0; i < 10; i++) {
	// 	node = list_next(list, node);
	// 	printf("element i: %d\n", *(int*)(list_node_value(list, node)));
	// }
	// Η παραπάνω μέθοδος έχει πολλά memory leaks
	for(ListNode node = list_first(list); node != LIST_EOF; node = list_next(list, node)) { 
		int* value = list_node_value(list, node); 
		printf("value: %d\n", *value);
		}

	list_destroy(list);	

	return 0;

} 
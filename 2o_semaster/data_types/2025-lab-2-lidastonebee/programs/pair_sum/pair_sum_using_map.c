#include <stdlib.h>

#include "pair_sum.h"

int compare_ints(Pointer a, Pointer b) {
    int* ia = a;
    int* ib = b;
    return *ia - *ib;       // αρνητικός, μηδέν ή θετικός, ανάλογα με τη διάταξη των a,b
    }

    Pair pair_sum_using_map(int target, Vector numbers) {
        Pair pair = malloc(sizeof(*pair));
        Map map = map_create(compare_ints, NULL, NULL);
        for(VectorNode node = vector_first(numbers); 
            node != VECTOR_EOF; 
            node = vector_next(numbers, node)) { 
            int* value = vector_node_value(numbers, node); 
            map_insert(map, value, value);
        }
        for(VectorNode node = vector_first(numbers); 
            node != VECTOR_EOF; 
            node = vector_next(numbers, node)) { 
            int* a = vector_node_value(numbers, node); 
            int b = target - *a; 
            int* pointer_of_b = &b;
            if (map_find(map, pointer_of_b) != NULL) {
                pair->first = *a;
                pair->second = b;
                map_destroy(map);
                return pair;
            }
    
            
        }
    
        map_destroy(map);
        free(pair);
        return NULL;
    
    }        
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int value;
    struct node *next;
} * List;

// Συνάρτηση για αντιστροφή λίστας
List reverse_list(List head) {
    List reversed = NULL; // Νέα λίστα (αντίστροφη)
    while (head != NULL) {
        // Δημιουργία νέου κόμβου
        List new_node = (List)malloc(sizeof(struct node));
        if (new_node == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        new_node->value = head->value;
        new_node->next = reversed; // Εισαγωγή στην αρχή της νέας λίστας
        reversed = new_node;

        head = head->next; // Προχώρηση στην αρχική λίστα
    }
    return reversed;
}

// Συνάρτηση για εκτύπωση λίστας
void print_list(List head) {
    while (head != NULL) {
        printf("%d ", head->value);
        head = head->next;
    }
    printf("\n");
}

// Συνάρτηση για απελευθέρωση μνήμης λίστας
void free_list(List head) {
    while (head != NULL) {
        List temp = head;
        head = head->next;
        free(temp);
    }
}

// Κύριο πρόγραμμα για δοκιμή
int main() {
    // Δημιουργία αρχικής λίστας: 12 -> 99 -> 37
    List list = (List)malloc(sizeof(struct node));
    list->value = 12;
    list->next = (List)malloc(sizeof(struct node));
    list->next->value = 99;
    list->next->next = (List)malloc(sizeof(struct node));
    list->next->next->value = 37;
    list->next->next->next = NULL;

    printf("Original list: ");
    print_list(list);

    // Αντιστροφή λίστας
    List reversed = reverse_list(list);
    printf("Reversed list: ");
    print_list(reversed);

    // Απελευθέρωση μνήμης
    free_list(list);
    free_list(reversed);

    return 0;
}

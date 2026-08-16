#include <stdio.h>
#include <stdlib.h>

typedef struct listnode * Listptr;
struct listnode {
int data;
Listptr next;
};

void insert_at_start(Listptr *list, int data) {
    Listptr newnode = malloc(sizeof(struct listnode));
    newnode->data = data;
    newnode->next = *list;
    *list = newnode;
}

Listptr add_at_start(Listptr list, int data) {
    Listptr newnode = malloc(sizeof(struct listnode));
    newnode->data = data;
    newnode->next = list;
    return newnode;
}

void delete_node_first(Listptr *list, int q) {
    if (*list == NULL) {
        printf("List is empty.\n");
        return;
    }
    Listptr temp = *list;
    Listptr prev = NULL;
    if (temp != NULL && temp->data == q) {
        *list = temp->next;  
        free(temp);          
        return;
    }
    while (temp != NULL && temp->data != q) {
        prev = temp;        
        temp = temp->next;  
    }
    if (temp != NULL) {
        prev->next = temp->next;  
        free(temp);               
    } else {
        printf("Element not found in the list.\n");
    }
}

void delete_node_all_before(Listptr *list, int q) {
    if (*list == NULL) {
        printf("List is empty.\n");
        return;
    }
    Listptr temp = *list;
    Listptr prev = NULL;
    if (temp != NULL && temp->data == q) {
        printf("No elements before the given element.\n");
        return;
    }
    while (temp != NULL && temp->data != q) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Element not found in the list.\n");
        return;
    }
    temp = *list;
    while (temp != NULL && temp->data != q) {
        Listptr to_delete = temp;
        temp = temp->next;
        free(to_delete);
    }
    *list = temp;  
}

void delete_node_all_after(Listptr *list, int q) {
    if (*list == NULL) {
        printf("List is empty.\n");
        return;
    }
    Listptr temp = *list;
    while (temp != NULL && temp->data != q) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Element not found in the list.\n");
        return;
    }
    if (temp->next == NULL) {
        printf("No elements after the given element.\n");
        return;
    }
    Listptr to_delete = temp->next;
    while (to_delete != NULL) {
        temp->next = to_delete->next;  
        free(to_delete);               
        to_delete = temp->next;       
    }
}

double average(Listptr list) {
    double result = 0;
    int counter = 0;
    Listptr temp = list;
    while(temp != NULL) {
        result += temp->data;         
        temp = temp->next;
        counter++;
    }
    if (counter == 0) {
        printf("The list is empty.\n");
        return 0;  
    } 
    else {
        return result / counter;  
    }
}

int main (){
    Listptr list = NULL;
    int i;
    while(scanf("%d", &i) == 1) {
    //insert_at_start(&list, i);
    list = add_at_start(list, i);
    } 
    Listptr temp;
    temp = list;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
    printf("The average of the inserted elements in the list is: %.2f\n", average(list));
    delete_node_first(&list, 5);
    printf("New list after deleting the node with value 5.\n");
    temp = list;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
    delete_node_all_after(&list, 7);
    printf("New list after deleting all nodes after 7.\n");
    temp = list;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
    delete_node_all_before(&list, 3);
    printf("New list after deleting all nodes before 3.\n");
    temp = list;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
    while(list != NULL) {
        temp = list;
        list = list->next;
    }
    free(temp);
    return 0;
}

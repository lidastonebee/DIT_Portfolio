#include <stdio.h>
#include <stdlib.h>

typedef struct tnode *Treeptr;
struct tnode {
    int data;
    Treeptr left;
    Treeptr right;
};

Treeptr new_node (int data) {
    Treeptr node = malloc(sizeof(struct tnode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Treeptr addtree(Treeptr tree, int data) {
    if (tree == NULL) {
        return new_node(data);
    }
    else if (data < tree->data) {
        tree->left = addtree(tree->left,data);     
    }
    else if (data > tree->data) {
        tree->right = addtree(tree->right,data);  
    }
    return tree;
}

// Επαναληπτική προσθήκη με δείκτη σε δείκτη
void addtree2(Treeptr *tree, int data) {
    while (*tree != NULL) {
        if (data < (*tree)->data) {
            tree = &((*tree)->left);
        } else if (data > (*tree)->data) {
            tree = &((*tree)->right);
        } else {
            // Το στοιχείο υπάρχει ήδη
            return;
        }
    }
    *tree = new_node(data);
}

void printtree(Treeptr tree) {
    if (tree == NULL) {
        return;
    }
    printtree(tree->left);
    printf("%d", tree->data);
    printtree(tree->right);
}

void freetree(Treeptr tree){
    if (tree == NULL) {
        return;
    }
    freetree(tree->left);
    freetree(tree->right);
    free(tree);    
}

int main() {
    Treeptr tree = NULL;
    int number;
    printf("Add a new node to the tree:\n");
    while (scanf("%d", &number) == 1) {
        tree = addtree(tree, number);
        printf("Add a new node to the tree:\n");
    }
    printf("The binary tree:\n");
    printtree(tree);
    freetree(tree);



    return 0;
}
// υλοποίησε το με δείκτη δε δείκτη και όχι με επιστροφή στο όνομα της
// Με επαναληπτικό τύπο
//Χρειάζομαι δύο δείκτες έναν που θα είναι η μαμά και ένα που θα είναι ο τρέχοντας κόμβος

#include <stdio.h>
#include <stdlib.h>

struct person {
    char *fname;
    char *lname;
    char *mname;
};

struct person *person_init(char *firstname, char *lastname, char *middlename) {
    struct person *p;
    p = malloc(sizeof(struct person));
    (*p).fname = firstname;
    p->lname = lastname;
    p->mname = middlename;
    return p;
}

struct person childof(struct person father, char *newname) {
    struct person c1, *c;
    //c = person_init(newname,father->lname,father->fname)
    c = malloc(sizeof(struct person));
    c->fname = newname;
    c->lname = father.lname;
    c->mname = father.fname;
    c1 = *c;
    free(c);
    return c1;
}

int main () {
    struct person *father = person_init("Nikolaos", "Papoutsas", "Markos");
    printf("The full name of my father is: %s %s %s\n", (*father).fname, (*father).lname, (*father).mname);
    struct person firstchild = childof(*father, "Amaryllis");
    printf("The full name of the fisrt child of my father is: %s %s %s\n", firstchild.fname, firstchild.lname, firstchild.mname);
    free(father);
    //free(firstchild);
    return 0;
}

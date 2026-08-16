#include <stdio.h>
#define MAXLEN 121

struct grading {
    char fname[80];
    char lname[80];
    int grade;
};

int main(int argc, char *argv[]) {
    // ΕΓΓΡΑΦΗ
    FILE *fp = fopen(argv[1], "wb");
    char buf[MAXLEN + 1];
    printf("Please enter a fullname and a grade:\n");

    fgets((buf, MAXLEN + 1, stdin));
    // αν δωθεί λάθος format
    sscanf(buf,);
    struct gradin;
    fwrite;
    fclose;
    // ΑΝΑΓΝΩΣΗ 
    fread;
    struct grading
    // Τυπώνω
    fclose;
}
size_t fread(void *ptr, size_t size, size_t count, FILE *fp)
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *fp)

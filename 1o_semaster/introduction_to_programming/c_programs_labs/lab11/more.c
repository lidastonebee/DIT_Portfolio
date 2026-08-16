#include <stdio.h>
#define MAXLEN 121

void pause_until_enter() {
    int c;
    printf("Press enter to continue...");
    while((c = getchar()) != '\n') {}
    // OR
    // int c;
    // printf("Press enter to continue...");
    // c = getchar()
    // while(c != "\n") {
    //    c = getchar();
    // }

}

int main(int argc, char *argv[]) {
    FILE *fp = NULL;
    char buf[MAXLEN + 1];
    int i = 1;
    if (argc !=2) return 1;
    fp = fopen(argv[1], "r");
    // Έλεγχος εάν αποτύχει το άνοιγμα του αρχείου
    //int max = 256;
    //char *buffer = malloc(max * sizeof(char));
    while(fgets(buf, MAXLEN + 1, fp) != NULL) {
        if ((i - 1) % 20 == 0 && i != 1) {
            pause_until_enter();
            printf("%d: %s ", i, buf);
        }
        else {
            printf("%d: %s ", i, buf);

        }

        i++;
    }
    fclose(fp);
    return 0;
}
#include <stdio.h>

int main() {
    int ch; 
    ch = getchar();
    while (ch != EOF) {
      printf("%02x" , ch);
      ch = getchar();
    }
    fflush(stdout);
    return 0;
}


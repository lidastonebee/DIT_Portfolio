#include <stdio.h>

int main() {
    int ch; 
    while (scanf("%02x", &ch) == 1) {
      putchar(ch);
    }
    fflush(stdout);
    return 0;
}

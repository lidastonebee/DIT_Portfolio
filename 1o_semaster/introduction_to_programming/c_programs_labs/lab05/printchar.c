#include <stdio.h>


int main () {
    for (char c = 33; c <= 105; c += 3) {
        printf ("%c - (dec: %d, hex: %02x)\n" , c , c, c);
        //putchar(c);        
    }
return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// First Way

int mystrlen(char *str) {
    int n = 0;
    while (*str != 0) { // (*str != '\0') or (*str)
        n++;
        str++;        
    } 
    return n;
}

// Second Way

int mystrlen2(char *str) {
    char *start = str;
    while (*str != 0) { // (*str != '\0') or (*str)
        str++;        
    } 
    return str - start;
}

char *mystrcat(char *s1, char *s2) {
    char *origin = s1;
    while (*s1 != 0) {
        s1++;
    }
    // while (*si++ = *s2++) {
    //    ;
    //} OR the following
    while (*s2 != 0) {
        *s1 = *s2; // *s1++ = *s2++
        s1++;
        s2++;
    }
    *s1 = 0;
    return origin;
}

void strtok_example() {
    char *p, s[] = "Little by little, one Little travels far.";
    p = strtok(s, " ,");
    while(p != NULL) {
        printf("%s\n", p);
        p = strtok(NULL, " ,.");
    }
}

int main () {
    char myarr[] = "Amaryllis Papoutsa";
    printf("The lenth of myarr is: %d\n", mystrlen2(myarr));
    char a1[50] = "Hello";
    char a2[] = " World!";
    printf("The final string is: %s\n", mystrcat(a1, a2));
    char strA[80] = "ABCDEFG";
    char strB[80] = "HIJKLMN";
    printf("%s\n", strcpy(strA, "This is a string."));
    printf("%s\n", strcpy(strB, "This is another string."));
    printf("The lenth of strA is: %d\n", mystrlen(strA));
    printf("The lenth of strB is: %d\n", mystrlen2(strB));
    int dif;
    dif = strcmp(strA,strB);
    if (!dif) {
        printf("Strings are equal.");
    }
    else if (dif > 0) {
        printf("strA is bigger (lexicographical) than strB\n");
    }
    else {
        printf("strB is bigger (lexicographical) than strA\n");
    }
    mystrcat(strA,strB);
    printf("The new string of strA is: %s\n", strA);
    strcat(strB,strA);
    printf("The new string of strB is: %s\n", strB);
    printf("Let's see strB break into pieces without punctuation marks.\n");
    char *p;
    p = strtok(strB, " .");
    while(p != NULL) {
        printf("%s\n", p);
        p = strtok(NULL, " .");
    }
    strtok_example();
    return 0;
}

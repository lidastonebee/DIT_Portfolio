// #include <stdio.h>

// int main() {
//   int sum = 0, words = 1, count = 0;
//   int c = getchar();
//   while (c != '\n') {
//     if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 0 && c <= 9))) {
//       words++;
//       sum +=count;
//       count = 0;

//     }
//     count++;
//     c = getchar();
//   }
//   double average = (double) sum / words;
//   printf("Total words: %d\n", words);
//   printf("Average word length: %.2f\n", average);
//   return 0;
// }

#include <stdio.h>

int main() {
    int sum = 0, words = 0, count = 0;
    int c = getchar();

    while (c != '\n') {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            count++;
        } else {
            if (count > 0) { // Έχει ανιχνευθεί μια λέξη
                words++;
                sum += count;
                count = 0;
            }
        }
        c = getchar();
    }

    // Υπολογισμός για την τελευταία λέξη αν δεν έκλεισε με μη-έγκυρο χαρακτήρα
    if (count > 0) {
        words++;
        sum += count;
    }

    // Εκτύπωση αποτελεσμάτων
    printf("Total words: %d\n", words);
    if (words > 0) {
        printf("Average word length: %.2f\n", (double)sum / words);
    } else {
        printf("Average word length: 0.00\n");
    }

    return 0;
}


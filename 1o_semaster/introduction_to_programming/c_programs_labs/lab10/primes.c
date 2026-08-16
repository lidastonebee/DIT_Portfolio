#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// Συνάρτηση για να δημιουργήσουμε έναν πίνακα με πρώτους αριθμούς μέχρι το όριο max
void sieve_of_eratosthenes(unsigned long long max, bool *primes) {
    for (unsigned long long i = 2; i * i <= max; i++) {
        if (primes[i]) {
            for (unsigned long long j = i * i; j <= max; j += i) {
                primes[j] = false;
            }
        }
    }
}

// Συνάρτηση για να βρούμε τον n-οστο πρώτο αριθμό
unsigned long long nth_prime(int n) {
    unsigned long long max = 10000000000;  // Καθορίζουμε το μέγιστο όριο για τον υπολογισμό (10 δισεκατομμύρια)
    
    // Δυναμική μνήμη για τον πίνακα με τους πρώτους αριθμούς
    bool *primes = (bool *)malloc((max + 1) * sizeof(bool));  
    if (primes == NULL) {
        printf("Σφάλμα μνήμης!\n");
        return -1;
    }

    // Αρχικοποιούμε όλους τους αριθμούς ως πρώτους
    for (unsigned long long i = 0; i <= max; i++) {
        primes[i] = true;
    }

    // Δημιουργούμε τον πίνακα με τους πρώτους αριθμούς
    sieve_of_eratosthenes(max, primes);

    // Μετράμε τους πρώτους αριθμούς και επιστρέφουμε τον n-οστο
    int count = 0;
    unsigned long long i;
    for (i = 2; i <= max; i++) {
        if (primes[i]) {
            count++;
            if (count == n) {
                free(primes);  // Απελευθερώνουμε τη μνήμη
                return i;
            }
        }
    }

    free(primes);  // Απελευθερώνουμε τη μνήμη
    return -1;  // Επιστρέφει -1 αν δεν βρεθεί ο πρώτος αριθμός (για πολύ μεγάλα n)
}

int main() {
    int n;

    // Ζητάμε από τον χρήστη τον αριθμό n
    printf("Δώσε τον αριθμό n (μέχρι 10 ψηφία): ");
    scanf("%d", &n);

    // Έλεγχος για να είναι ο αριθμός εντός του επιτρεπόμενου εύρους των 10 ψηφίων
    if (n < 1 || n > 10000000000) {
        printf("Ο αριθμός πρέπει να είναι μεταξύ 1 και 10,000,000,000.\n");
        return 1;  // Λήξη προγράμματος με σφάλμα
    }

    // Υπολογίζουμε τον n-οστο πρώτο αριθμό
    unsigned long long prime_number = nth_prime(n);

    if (prime_number != -1) {
        // Εμφανίζουμε το αποτέλεσμα
        printf("Ο %d-οστος πρώτος αριθμός είναι: %llu\n", n, prime_number);
    } else {
        printf("Ο αριθμός είναι εκτός του υπολογιστικού εύρους.\n");
    }
#include <stdio.h>
#include <gmp.h>

void find_nth_prime(int n) {
    mpz_t num;
    mpz_init(num);
    
    int count = 0;
    mpz_set_ui(num, 2);  // Αρχικοποιούμε το πρώτο αριθμό (2)
    
    while (count < n) {
        if (mpz_probab_prime_p(num, 25)) {  // Δοκιμάζουμε αν ο αριθμός είναι πρώτος
            count++;
        }
        if (count < n) {
            mpz_add_ui(num, num, 1);  // Αυξάνουμε τον αριθμό
        }
    }
    
    gmp_printf("Ο %d-οστος πρώτος αριθμός είναι: %Zd\n", n, num);
    mpz_clear(num);  // Απελευθερώνουμε τη μνήμη
}

int main() {
    int n;
    
    printf("Δώσε τον αριθμό n (μέχρι 10 ψηφία): ");
    scanf("%d", &n);
    
    if (n < 1 || n > 10000000000) {
        printf("Ο αριθμός πρέπει να είναι μεταξύ 1 και 10,000,000,000.\n");
        return 1;
    }

    find_nth_prime(n);
    
    return 0;
}

    return 0;
}

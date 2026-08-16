#include <stdio.h>
#include <stdlib.h>

// Συνάρτηση για να γεμίσουμε την περιοχή με χρώμα 1
void flood_fill(int **matrix, int x, int y, int size) {
    // Αν το κελί είναι εκτός ορίων ή έχει ήδη το χρώμα 1, επιστρέφουμε
    if (x < 0 || x >= size || y < 0 || y >= size || matrix[x][y] == 1) {
        return;
    }

    // Γεμίζουμε το κελί με το χρώμα 1
    matrix[x][y] = 1;

    // Αναδρομική κλήση για τις γειτονικές θέσεις (πάνω, κάτω, αριστερά, δεξιά)
    flood_fill(matrix, x + 1, y, size); // Κάτω
    flood_fill(matrix, x - 1, y, size); // Πάνω
    flood_fill(matrix, x, y + 1, size); // Δεξιά
    flood_fill(matrix, x, y - 1, size); // Αριστερά
}

int main() {
    FILE *file = fopen("picture.txt", "r");
    if (file == NULL) {
        printf("Αποτυχία άνοιγμα αρχείου.\n");
        return 1;
    }

    int size, start_x, start_y;
    fscanf(file, "%d", &size); // Διαβάζουμε τη διάσταση του πίνακα
    fscanf(file, "%d %d", &start_x, &start_y); // Διαβάζουμε το σημείο εκκίνησης (0 βασισμένο)

    // Δημιουργία του πίνακα εικόνας
    int **matrix = (int **)malloc(size * sizeof(int *));
    for (int i = 0; i < size; i++) {
        matrix[i] = (int *)malloc(size * sizeof(int));
    }

    // Διαβάζουμε την εικόνα από το αρχείο
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fscanf(file, "%1d", &matrix[i][j]); // Διαβάζουμε ένα μόνο χαρακτήρα ως 0 ή 1
        }
    }

    // Κλείσιμο του αρχείου
    fclose(file);

    // Γεμίζουμε με το χρώμα 1 την κλειστή περιοχή που ξεκινά από το (start_x, start_y)
    flood_fill(matrix, start_x, start_y, size);

    // Εκτύπωση της τελικής εικόνας
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d", matrix[i][j]);
        }
        printf("\n");
    }

    // Αποδέσμευση της μνήμης
    for (int i = 0; i < size; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}

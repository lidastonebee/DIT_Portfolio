    # Υπολογισμός floor(log2(n)) επαναληπτικά μέχρι να δοθεί το 0

#---------------------- text segment ---------------------#

    .text              
    .globl __start

__start:               # Εκκίνηση προγράμματος

beginning: 
    li a7, 4                 
    la a0, phrase           # Εκτύπωσε το μήνυμα
    ecall

    li a7, 5                # Διάβασε ακέραιο από το χρήστη
    ecall
    mv t0, a0               # t0 = n

    beq t0, zero, exit      # Αν είναι 0, έξοδος
    blt t0, zero, error     # Αν είναι αρνητικός, λάθος

    li t1, 0                # t1 = μετρητής floor(log2(n))
    mv t2, t0               # t2 = προσωρινή μεταβλητή για διαιρέσεις

compute_log:
    srli t2, t2, 1          # t2 = t2 / 2
    beq t2, zero, print     # Όταν φτάσει το μηδέν, τελείωσε
    addi t1, t1, 1          # αύξησε τον μετρητή
    j compute_log

print:
    li a7, 4
    la a0, result_msg       # Εκτύπωσε "floor(log2(n)) = "
    ecall

    li a7, 1
    mv a0, t1               # Εκτύπωσε το αποτέλεσμα
    ecall

    li a7, 4
    la a0, new_line         # Εκτύπωσε αλλαγή γραμμής
    ecall

    j beginning             # Επιστροφή στην αρχή

error:
    li a7, 4
    la a0, error_msg        # Εκτύπωσε μήνυμα λάθους
    ecall
    j beginning

exit:
    li a7, 10
    ecall

#---------------------- data segment ---------------------#

    .data
phrase:     .asciz "Enter a positive number (0 to exit): "
result_msg: .asciz "floor(log2(n)) = "
error_msg:  .asciz "Invalid input! Please enter a positive number.\n"
new_line:   .asciz "\n"

#----------------------- End of File ---------------------#

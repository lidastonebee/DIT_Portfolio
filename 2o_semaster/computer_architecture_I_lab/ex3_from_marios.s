    # Υπολογισμός floor(log2(n)) επαναληπτικά μέχρι να δοθεί το 0

#---------------------- text segment ---------------------#

    .text              
    .globl __start

__start:               # Εκκίνηση προγράμματος

beginning: 
    li a7, 4                 
    la a0, phrase           # Εκτύπωσε το μήνυμα
    ecall

    li a7, 8 
    la a0, string1
    li a1, 20               # Διάβασε ακέραιο από το χρήστη
    ecall
    mv t0, a0               # t0 = n
    
    li a7, 8
    la a0, string2 
    li a1, 20               # Διάβασε ακέραιο από το χρήστη
    ecall
    mv s0, a0               # t0 = n
    
# Υπολόγισε το μήκος της συμβολοσειράς
    #la t0, str        # t0 δείκτης στη συμβολοσειρά
    li t1, 0          # t1 = μήκος

length_loop:
    lb t2, 0(t0)
    beq t2, zero, sort
    addi t1, t1, 1
    addi t0, t0, 1
    j length_loop

# Bubble Sort αλγόριθμος
sort:
    la t0, str         # Επιστροφή στην αρχή της συμβολοσειράς
    mv t3, t1          # t3 = μήκος

outer_loop:
    addi t3, t3, -1
    blez t3, print     # Αν t3 <= 0, τέλος ταξινόμησης

    li t4, 0           # t4 = εσωτερικός δείκτης

inner_loop:
    la t0, str
    add t0, t0, t4     # δείκτης στον τρέχοντα χαρακτήρα
    addi t5, t4, 1
    bge t5, t3, outer_loop   # τέλος εσωτερικού βρόχου

    lb t6, 0(t0)       # χαρακτήρας στη θέση t4
    lb t7, 1(t0)       # χαρακτήρας στη θέση t4+1

    bge t6, t7, no_swap
    j skip_swap

no_swap:
    sb t7, 0(t0)       # swap
    sb t6, 1(t0)

skip_swap:
    addi t4, t4, 1
    j inner_loop

print:
    li a7, 4
    la a0, result_msg
    ecall

    li a7, 4
    la a0, str
    ecall

    li a7, 4
    la a0, newline
    ecall

exit:
    li a7, 10
    ecall
#---------------------- data segment ---------------------#

    .data
phrase:     .asciz "Enter two strings: "
string1:    .space 20
string2:    .space 20
result_msg: .asciz "floor(log2(n)) = "
error_msg:  .asciz "Invalid input! Please enter a positive number.\n"
new_line:   .asciz "\n"

#----------------------- End of File ---------------------#

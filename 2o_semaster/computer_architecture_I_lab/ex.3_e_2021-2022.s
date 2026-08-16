    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
    
    la a0, phrase
    li a7, 4
    ecall

    la a0, new_line
    li a7, 4
    ecall

    li a7, 8
    la a0, string_1
    li a1, 21
    ecall
    
    la a0, phrase
    li a7, 4
    ecall

    la a0, new_line
    li a7, 4
    ecall

    li a7, 8
    la a0, string_2
    li a1, 21
    ecall
    
    la t0, string_1
    
loop1:
    lb t1, 0(t0)
    beq t1, zero, exit1
    addi s1, s1, 1
    addi t0, t0, 1
    j loop1
exit1:
    addi s1, s1, -1
    la t0, string_2
loop2:
    lb t2, 0(t0)
    beq t2, zero, exit2
    addi s2, s2, 1
    addi t0, t0, 1
    j loop2
exit2:
    addi s2, s2, -1
    la t5, reversed
    
    blt s1, s2, move1    # Αν string_1 μικρότερο από string_2 πήγαινε move1

    # Αν string_1 είναι μεγαλύτερο ή ίσο, t1=string_1, t2=string_2
    la t1, string_1
    la t2, string_2
    j comp_chars

move1:
    la t1, string_2     # t1 = μεγαλύτερη (εδώ string_2)
    la t2, string_1     # t2 = μικρότερη
comp_chars:
    lb t3, 0(t1)         # τρέχων χαρακτήρας μεγαλύτερης
    beq t3, zero, exit   # αν τελείωσε η μεγαλύτερη, τελείωσε

    # Ξεκινάμε σάρωση μικρότερης
    add t4, zero, zero          # σημαία βρέθηκε; 0=δεν βρέθηκε, 1=βρέθηκε
    add t6, t2, zero            # προσωρινός δείκτης στη μικρότερη

scan_small:
    lb s7, 0(t6)         # χαρακτήρας μικρότερης
    beq s7, zero, check_found # αν φτάσαμε στο τέλος μικρότερης

    beq t3, s7, found_char   # αν βρήκαμε τον χαρακτήρα

    addi t6, t6, 1
    j scan_small

found_char:
    addi t4, t4, 1             # θέτουμε σημαία βρέθηκε
check_found:
    beq t4, zero, store_char # αν δεν βρέθηκε, αποθήκευσε

    # αν βρέθηκε, προχώρα στον επόμενο χαρακτήρα της μεγαλύτερης
    addi t1, t1, 1
    j comp_chars

store_char:
    sb t3, 0(t5)         # αποθήκευση στον reversed
    addi t5, t5, 1
    addi t1, t1, 1
    j comp_chars

exit:
    la a0, reversed
    li a7, 4
    ecall        
    
     
    li a7, 10
    ecall          # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
phrase: .asciz "Please enter a string:"    
new_line: .asciz "\n"
string_1: .space 21
string_2: .space 21
reversed: .space 21

		




#----------------------- End of File ---------------------#

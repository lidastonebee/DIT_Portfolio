  # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...

    la t0, A
    addi s3, s3, 0
    addi s0, s0, 32
    addi s1, s1, 126
    addi s2, s2, 20
     
    # Απάντηση ερωτήματος Β2
    # Οι εντολές blt, bgt και bne, δηλαδή εκείνες των διακλαδώσεων
    # δημιουργούν κινδύνους ελέγχου (control hazards), οι οποίοι
    # έχουν μεγαλύτερη επίδραση στον χρόνο εκτέλεσης του προγράμματος,
    # από τους κινδύνους δεδομένων. Αυτό συμβαίνει διότι προκειμένου 
    # να αποφασίσουν πιο μονοπάτι θα διαλέξουν στη συνέχεια, πρέπει
    # πρώτα να γίνει σύγκριση των καταχωρητών και στη συνέχεια o program
    # counter να αλλάξει κατάλληλα σηματοδοτώντας την επόμενη εντολή. 
    # Αυτό συνήθως απαιτεί, όπως παρατηρούμε και στον προσομοιωτή, 3
    # stalls, ενώ οι κίνδυνοι δεδομένων στην χειρότερη περίπτωση
    # (όταν η επόμενη εντολή χρειάζεται το περιέχομενο του καταχωρητή
    # στον οποίο η τρέχουσα εντολή δεν έχει γράψει ακόμη) θα χρειαζόντουσαν
    # 2 stalls.  
    
loop:
    
    lw t1, 0(t0)
    blt t1, s0, continue
    bgt t1, s1, continue
    addi s3, s3, 1
continue:
    addi s2, s2, -1
    addi t0, t0, 4
    bne s2, zero loop
    
    la t0, result
    sw s3, 0(t0)             
    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...
    
    
    

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
result: .word 0    
A: .word 23, 57, 3, -6, 0, 400, 120, -56, 43, 10
   .word 36, 547, -11, 42, 1, 145, 57, -760, 32, 90





#----------------------- End of File ---------------------#
    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
		
    srli t1, s0, 24
    slli t2, s0, 24
    srli t3, s0, 16
    slli t3, t3, 24
    srli t3, t3, 16
    srli t4, s0, 8
    slli t4, t4, 24
    srli t4, t4, 8
    or t1, t1, t2
    or t3, t3, t4
    or t1, t1, t3
    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.



#----------------------- End of File ---------------------#
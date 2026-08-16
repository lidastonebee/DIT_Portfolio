    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...

    li a7, 6
    ecall
    la t0, number_0
    flw fa1, 0(t0)
    fadd.s fa1, fa0, fa1 
    li a7, 6
    ecall
    la t0, number_0
    flw fa2, 0(t0)
    fadd.s fa2, fa0, fa2
    fadd.s fa3, fa1, fa2 
    la t0, number_2
    flw fa4, 0(t0)
    fdiv.s fa3, fa3, fa4
    fmv.s fa0, fa3
     
    li a7, 2
    ecall
    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
number_2: .float 2
number_0: .float 0



#----------------------- End of File ---------------------#

    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here
    la a0, Bytes
    lw s0, 0(a0)


    # Your program code goes here...
		


    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
 Bytes: .byte 0x11, 0x22, 0x33, 0x44
 Word: .word 0x88776655



#----------------------- End of File ---------------------#
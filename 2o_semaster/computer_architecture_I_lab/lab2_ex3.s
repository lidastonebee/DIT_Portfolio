    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

    __start:               # Execution starts here

    la t0, Elements
    
    lw t0, 4(t0)
    lw t0, 4(t0)
    addi t3, t0, 8
    addi t4, t3, 16
    sw t4, 4(t0)
    addi t0, t0, 24
    addi t4, zero, 12 
    sw t4, 0(t0)
    sw t3, 4(t0)
    
    #.
    #.
    #.
    
    
    lw t0, 4(t0)
    lw t0, 4(t0)
    lw s0, 0(t0)
    


    # Your program code goes here...
		


    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
Elements: .word 1, 0x10010020, 9, 0#0x10010028
          .word 5, 0x10010018, 7, 0x10010008
          .word 3, 0x10010010, 0, 0#12



#----------------------- End of File ---------------------#

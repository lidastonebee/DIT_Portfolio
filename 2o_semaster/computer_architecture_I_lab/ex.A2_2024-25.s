  # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...

    la t0, x
    lw t1, 0(t0)
    lw t2, 4(t0)
    lw t3, 8(t0)
    add a1, zero, t1 
    add a2, zero, t2
    add a3, zero, t3  

    jal ra, my_fun
    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...
    
    
my_fun:
    #a01, a2, a3
    ble a1, a2 _zero
    addi a0, a0, 1
    bge a1, a3, _zero
    j exit
        
    
_zero: 
    addi a0, a0, 0
    bge a1, a3, exit
    addi a0, a0, 1
exit:
    jalr zero, 0(ra)
        
    
    

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
x: .word -7
y: .word -3
z: .word -10



#----------------------- End of File ---------------------#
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

   
    li s0, 0
    la t0, string_1

loop:
    lb t1, 0(t0)
    beq t1, zero, exit
    addi s0, s0, 1
    addi t0, t0, 1
    j loop

    la t0, string_1
    
exit:
    li t1, 0             
    la t0, string_1      
    addi t6, s0, -1      
loop1:    
    add t2, t6, zero
loop2:    
    addi t3, t2, -1
    add s2, t2, t0
    add s3, t3, t0
    lb t4, 0(s2)
    lb t5, 0(s3)
    bge t4, t5, no_swap 
    sb t5, 0(s2)
    sb t4, 0(s3)
no_swap:
    addi t2, t2, -1
    bge t2, t1 loop2
    addi t1, t1, 1
    ble t1, t6, loop1    


    la a0, result
    li a7, 4
    ecall

    la a0, string_1
    li a7, 4
    ecall

    li a7, 10
    ecall          # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
phrase: .asciz "Please enter a string:"    
result: .asciz "The sorted string is:"
new_line: .asciz "\n"
string_1: .space 21
string_2: .space 21

		




#----------------------- End of File ---------------------#

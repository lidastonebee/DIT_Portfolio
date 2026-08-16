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
    la t3, reversed
    bgt s1, s2 skip
    
    la t0, string_2
    mv t4, s2
    add t5, t0, t4      
    addi t5, t5, -1
again1:    
    lb t6, 0(t5)
    sb t6, 0(t3)
    addi t3, t3, 1
    addi t5, t5, -1
    addi t4, t4, -1
    bne t4, zero again1
    j last
    
    
skip:
    la t0, string_1
    mv t4, s1
    add t5, t0, t4      
    addi t5, t5, -1      
again2:    
    lb t6, 0(t5)
    sb t6, 0(t3)
    addi t3, t3, 1
    addi t5, t5, -1
    addi t4, t4, -1
    bne t4, zero again2

last:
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

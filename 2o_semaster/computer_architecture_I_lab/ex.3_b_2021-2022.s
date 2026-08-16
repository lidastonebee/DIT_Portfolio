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
    addi t3, s0, -1
    la t1, string_1
    la t2, string_2
    li t0, 0
    mv s6, t1
start:    
    lb s1, 0(t1)
    lb s2, 0(t2)
    bne s1, s2, continue
    addi t0, t0, 1
    beq t0, t3 found
    addi t1, t1, 1
    addi t2, t2, 1
    j start
continue:
    li t0, 0
    addi t2, t2, 1
    add t1, s6, zero
    lb s2, 0(t2)
    bne s2, zero start
    
    beq t0, zero not_found          
        
found:
    la a0, it_is
    li a7, 4
    ecall  
    j last 
    
not_found:
    la a0, it_is_not
    li a7, 4
    ecall          

last:
    li a7, 10
    ecall          # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
phrase: .asciz "Please enter a string:"    
it_is: .asciz "Τhe first string is a subset of the second"
it_is_not: .asciz "Τhe first string is a not subset of the second"
new_line: .asciz "\n"
string_1: .space 21
string_2: .space 21

		




#----------------------- End of File ---------------------#

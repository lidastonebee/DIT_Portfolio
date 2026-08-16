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

    la t1, string_1
    la t2, string_2
    la t3, result     

first:
    lb s1, 0(t1)
    beq s1, zero second
    sb s1, 0(t3)
    addi t1, t1, 1
    addi t3, t3, 1
    j first

second:
    lb s2, 0(t2)
    beq s2, zero exit
    sb s2, 0(t3)
    addi t2, t2, 1
    addi t3, t3, 1
    j second
exit:
     
    li a7, 10
    ecall          # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
phrase: .asciz "Please enter a string:"    
new_line: .asciz "\n"
string_1: .space 21
string_2: .space 21
result: .space 42

		




#----------------------- End of File ---------------------#

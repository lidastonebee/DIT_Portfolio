    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here

    # Your program code goes here...
    
    
    # 1st operation: number1 + number1
    la a0, number1
    lw t0, 0(a0)
    add s0, t0, t0   # s0 = number1 + number1
    add a0, zero, s0 # Move the result to a0 for printing
    li a7, 1         # System call: print integer
    ecall

    # Print new line
    la a0, new_line
    li a7, 4
    ecall

    # 2nd operation: number2 + number3
    la a0, number2
    la a1, number3
    lw t0, 0(a0)
    lw t1, 0(a1)
    add s1, t0, t1   # s1 = number2 + number3
    add a0, zero, s1 # Move the result to a0 for printing       
    li a7, 1
    ecall

    # Print new line
    la a0, new_line
    li a7, 4
    ecall

    # 3rd operation: number4 + number5
    la a0, number4
    la a1, number5
    lw t0, 0(a0)
    lw t1, 0(a1)
    add s2, t0, t1   # s2 = number4 + number5
    add a0, zero, s2 # Move the result to a0 for printing     
    li a7, 1
    ecall

    # Print new line
    la a0, new_line
    li a7, 4
    ecall

    # 4th operation: number5 + number5
    la a0, number5
    lw t0, 0(a0)
    add s3, t0, t0   # s3 = number5 + number5
    add a0, zero, s3  # Move the result to a0 for printing
    li a7, 1
    ecall

    # Print new line
    la a0, new_line
    li a7, 4
    ecall

    
    li  a7, 10		# Done, terminate program
    ecall              # au revoir...
   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.

new_line:	.ascii "\n"
number1:	.word 1073741823   # +1,073,741,823
number2:	.word 2147483647   # +2,147,483,647
number3:	.word 1            # +1
number4:	.word -2147483648  # −2,147,483,648
number5:	.word -1           # −1

#----------------------- End of File ---------------------#

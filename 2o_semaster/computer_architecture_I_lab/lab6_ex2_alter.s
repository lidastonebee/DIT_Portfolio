    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              		# Program code goes in this section
    .globl __start

__start:               		# Execution starts here


    # Your program code goes here...
    
    
    la a0, numbers
    lw t0, 12(a0)		# Load first number in register
    lw t1, 16(a0)		# Load second number in register
    add t2, t0, t1
    srli t0, t0, 31
    srli t1, t1, 31
    srli t2, t2, 31
    add t2, t0, t1
    and t3, t0, t1
    and t4, t0, t2
    and t5, t1, t2
    or t6, t3, t4
    or s7, t6, t5
    bne s7, zero continue
    addi s1, zero, 1
continue:
         
          
    li  a7, 10         		# Done, terminate program
    ecall              		# au revoir...


                   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
    
    
numbers:	.word 1073741823 
		.word 2147483647 
		.word 1
		.word -2147483648
		.word -1 



#----------------------- End of File ---------------------#

# truth table no. 5
#Si Ai Bi Ci+1
#0 0 0 0
#0 0 1 1
#0 1 0 1
#0 1 1 1
#1 0 0 0
#1 0 1 0
#1 1 0 0
#1 1 1 0

    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              		# Program code goes in this section
    .globl __start

__start:               		# Execution starts here


    # Your program code goes here...
    
    
    la a0, numbers
    lw t0, 4(a0)		# Load first number in register
    lw t1, 8(a0)		# Load second number in register
    li s1, 1			# s1 = 1
    li s5, 32			# Counter of bytes
    
loop:   
 
    addi s5, s5, -1		# Reduce the counter
    andi t3, t0, 1		# Isolate the LSB (Less Significant Bit) of the first number
    andi t4, t1, 1		# Isolate the LSB (Less Significant Bit) of the second number
    
    and t5, t3, t4		# Calculate the sum of the LSB
    li s3, 1			# S = 1
    bne t5, s1, continue_1  
    li s3, 0			# S = 0
 
continue_1:  

    li s4, 0			# Starting calculating the carry (C_{i+1})
    				# In order to calculate the carry we use the truth table      
          			# no. 5 we have completed in the exercise (see in the bottom of the file)      

    or t6, t3, t4		# Continue the calculation of the carry
    bne t6, s1, continue_2
    li s4, 1
    
continue_2: 
    
    srli t0, t0, 1		# Moving to the next bit of the first number
    srli t1, t1, 1		# Moving to the next bit of the second number   
    bne s5, zero loop		# Exit when we have traversed all the number, all the 32-bits
    
exit: 
          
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

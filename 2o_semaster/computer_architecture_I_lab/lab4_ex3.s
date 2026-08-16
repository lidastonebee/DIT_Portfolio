    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here
 
    li a7, 4                 
    la a0, phrase	# Print a mesage on the screen
    ecall

    li a7, 8            
    la a0, memory	# The user enter the string              
    li a1, 32                 
    ecall

    la t0, memory              

beginning:
    lbu t1, 0(t0)	# We load byte by byte in order to traverse  
                 	# all the characters of the string
    beq t1, zero, exit 	# We finish when we reach the null byte
    
    li t2, 'a'
    li t3, 'z'
    blt t1, t2, continue	# We check if the letter is between 'a'-'z'	   
    bgt t1, t3, continue   

   
    li t4, 32
    sub t1, t1, t4	# We convert the lower letter into the capital one
    sb t1, 0(t0)              

continue:
    addi t0, t0, 1	# Move to the next character    
    j beginning

exit:
    
    li a7, 4
    la a0, memory	# Print the new string
    ecall

    li a7, 4
    la a0, new_line	# Print new line
    ecall
    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
memory:     .space 32           
phrase:     .asciz "Enter a string: "
new_line:    .asciz "\n"



#----------------------- End of File ---------------------#

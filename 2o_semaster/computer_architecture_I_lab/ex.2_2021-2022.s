    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
   la a0, first
   addi a7, zero, 4
   ecall 
   addi a7, zero, 6
   ecall

   la s0, A
   add t0, zero, zero
   addi t1, zero, 1	# Left
   addi t2, zero, 10	# Right
loop:
   add t3, t1, t2
   srli t3, t3, 1	# M  
   slli s1, t3, 2
   add s1, s0, s1   
   flw f1, 0(s1)
   feq.s t4, f1, fa0      # If If A[M] = given_number
   bne t4, zero, found   
   flt.s t4, f1, fa0      # If A[M] < given_number
   beq t4, zero, continue_to_the_left
   fgt.s t4, f1, fa0      # If A[M] > given_number
   beq t4, zero, continue_to_the_right
found:   
   addi t0, t0, 1
   j exit
continue_to_the_right:
   addi t1, t3, 1
   j next
continue_to_the_left:
   addi t2, t3, -1  
next:    
   ble t1, t2, loop       
exit:
   beq t0, zero continue
   la a0, message
   addi a7, zero, 4
   ecall
   add a0, t3, zero
   addi a7, zero, 1
   ecall
   j last
continue:
   la a0, print
   addi a7, zero, 4
   ecall
   la a0, new_line
   addi a7, zero, 4
   ecall
last:      
   
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
first: .asciz "Please enter a float number:"    
print: .asciz "The number was not found!"
new_line: .asciz "\n"
message: .asciz "Element found in the index of the table with number:"
A:	.float	-58.7, -12.5, -9.0, 2.2, 11.6, 20.6, 25.7, 50.9, 114.7, 260.1
		




#----------------------- End of File ---------------------#

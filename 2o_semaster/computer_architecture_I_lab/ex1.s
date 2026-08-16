    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...

    	la t0, A
    	addi t1, zero, 20 # counter		
loop:   addi a7, zero, 5
    	ecall
    	ble a0, zero, skip
    	sw a0, 0(t0)
skip: 	addi t1, t1, -1
      	addi t0, t0, 4
      	bne t1, zero, loop
      	
      	la t0, A
      	add a0, zero, t0
      	jal ra, func
      	addi a7, zero, 1
      	ecall
      	
      	li  a7, 10         # Done, terminate program
    	ecall              # au revoir...
      	
func:	add s0, zero, zero
	addi t3, zero, 20
loop2:	lw t2, 0(a0)
	add s0, s0, t2
	addi a0, a0, 4
	addi t3, t3, -1
	bne t3, zero, loop2
	add a0, zero, s0
	jalr zero, 0(ra)
 

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
A:	.word 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.word 0, 0, 0, 0, 0, 0, 0, 0, 0, 0



#----------------------- End of File ---------------------#
    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here

	la a1, numbers
	lw x6, 0(a1)
	lw x7, 4(a1)
	lw x8, 8(a1)
	lw x9, 12(a1)
label_1:	andi x1, x7, 1
		beq x1, x0, case_1
		#add x12, x12, x6
		add x10, x10, x6
case_1:		srli x7, x7, 1
		slli x6, x6, 1
		bne x7, x0, label_1				
label_2:	andi x1, x9, 1
		beq x1, x0, case_2
		#add x5, x5, x8
		add x10, x10, x8
case_2:		srli x9, x9, 1
		slli x8, x8, 1
		bne x9, x0, label_2
Exit:		#add x10, x12, x5
    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
numbers:	.word 25
	.word 12
	.word 41
	.word 17



#----------------------- End of File ---------------------#

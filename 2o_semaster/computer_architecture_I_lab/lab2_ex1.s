    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
		
    	xor x5, x5, x6
	xor x6, x6, x5
	xor x5, x5, x6
	xor x6, x6, x7
	xor x7, x7, x6
	xor x6, x6, x7
	xor x7, x7, x8
	xor x8, x8, x7
	xor x7, x7, x8
	xor x8, x8, x9
	xor x9, x9, x8
	xor x8, x8, x9
	xor x9, x9, x10
	xor x10, x10, x9
	xor x9, x9, x10

    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
 A: .word 2
 B: .word 3
 sum: .word 0




#----------------------- End of File ---------------------#

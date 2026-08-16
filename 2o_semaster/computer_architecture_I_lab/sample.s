    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
    la t0, A
    addi t1, x0, 0 # i
    #addi t2, x0, 396 # i ending point
    addi t2, x0, 99   # i ending point
loop: add t3, x0, t2 # j
      add t4, x0, t1 # j ending point
loop2: #addi t5, t3, -4 # j-1
        addi t5, t3, -1 # j-1
        slli t6, t3, 2
        slli s6, t5, 2
        #add s0, t0, t3 # j'th address
	#add s1, t0, t5 #j-1'th address
	add s0, t0, t6 # j'th address
	add s1, t0, s6 #j-1'th address
	lw s2, 0(s0)
	lw s3, 0(s1)
	bgt s2, s3, label
	sw s2, 0(s1)
	sw s3, 0(s0)
label:  #addi t3, t3, -4
        addi t3, t3, -1
	bne t3, t4, loop2
	#addi t1, t1, 4
	addi t1, t1, 1
	bne t1, t2, loop
      


    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
A:	.word	100, 99, 98, 97, 96, 95, 94, 93, 92, 91,
		90, 89, 88, 87, 86, 85, 84, 83, 82, 81,
		80, 79, 78, 77, 76, 75, 74, 73, 72, 71,
		70, 69, 68, 67, 66, 65, 64, 63, 62, 61,
		60, 59, 58, 57, 56, 55, 54, 53, 52, 51,
		50, 49, 48, 47, 46, 45, 44, 43, 42, 41,
		40, 39, 38, 37, 36, 35, 34, 33, 32, 31,
		30, 29, 28, 27, 26, 25, 24, 23, 22, 21,
		20, 19, 18, 17, 16, 15, 14, 13, 12, 11,
		10, 9, 8, 7, 6, 5, 4, 3, 2, 1



#----------------------- End of File ---------------------#

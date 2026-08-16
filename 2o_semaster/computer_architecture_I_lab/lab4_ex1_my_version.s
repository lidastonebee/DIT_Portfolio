    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
		
    addi a7, zero, 5
    ecall
    la t0, lim1
    lw t1, 0(t0)
    mv s0, a0
    blt s0, t1, label1
    lw t1, 4(t0)
    bgt s0, t1, label1
    la a0, msg1
    addi a7, zero, 4
    ecall
    la a0, new_line
    addi a7, zero, 4
    ecall
    #j exit # Uncomment this line for the second version of the exercise

label1: lw t1, 8(t0)
	blt s0, t1, label2
	lw t1, 12(t0)
	bgt s0, t1, label2
	la a0, msg2
        addi a7, zero, 4
	ecall
	la a0, new_line
	addi a7, zero, 4
	ecall
	#j exit # Uncomment this line for the second version of the exercise
label2: la a0, msg3
        addi a7, zero, 4
	ecall
	la a0, new_line
	addi a7, zero, 4
	ecall

#First approach, didn't work
            
#    srli t0, a0, 8
#    beq t0, zero, Message1
#    srli t0, t0, 8
#    beq t0, zero, Message2
#    srli t0, t0, 16
#    beq t0, zero, Message3
    
#Message1:	la a0, msg1
#		addi a7, zero, 4
#		ecall
#		la a0, new_line
#		addi a7, zero, 4
#		ecall
#		j End
#Message2:	la a0, msg2
#		addi a7, zero, 4
#		ecall
#		la a0, new_line
#		addi a7, zero, 4
#		ecall
#		j End
#Message3:	la a0, msg3
#		addi a7, zero, 4
#		ecall
#		la a0, new_line
#		addi a7, zero, 4
#		ecall
#		j End

    

exit:    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
new_line:	.asciz "\n"		
msg1:	.asciz "The number fits in one byte\n"
msg2:	.asciz "The number fits in two bytes\n"
msg3:	.asciz "The number fits in four bytes\n"
lim1:	.word -128
lim2:	.word 127
lim3:	.word -65536
lim4:	.word 65335




#----------------------- End of File ---------------------#

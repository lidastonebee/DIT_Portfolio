    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
    la t0, Number1
    lw s0, 0(t0)
    lw s1, 4(t0)
    xor s3, s0, s1
loop:    andi s4, s3, 1	#The lsb
    beq s4, zero, label
    addi s5, s5, 1
label:	srli s3, s3, 1
	beq s3, zero, exit
	j loop
    
exit:	    
    

 
       

    

    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
Number1:	.word 15
Number2: 	.word 0



#----------------------- End of File ---------------------#

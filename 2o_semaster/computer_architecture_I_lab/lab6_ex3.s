    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              		# Program code goes in this section
    .globl __start

__start:               		# Execution starts here


    # Your program code goes here...
    
    
    la a0, x
    lw t0, 0(a0)
    lw t1, 4(a0)
    mul t2, t0, t1
    sw t2, 8(a0)
    mulh t2, t0, t1
    sw t2, 12(a0)
    mulhu t2, t0, t1
    sw t2, 16(a0)
    mulhsu t2, t0, t1
    sw t2, 20(a0)
    
          
    li  a7, 10         		# Done, terminate program
    ecall              		# au revoir...


                   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
    
    
x:	.word -2147483648
y:	.word -1073741824
first:	.word 0
second:	.word 0 
third:	.word 0
forth:	.word 0 



#----------------------- End of File ---------------------#

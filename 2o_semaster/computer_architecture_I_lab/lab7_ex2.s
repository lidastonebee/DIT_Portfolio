    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
		
    la t0, x
    flw f0, 0(t0)
    flw f1, 4(t0)
    flw f2, 8(t0)
    flw f3, 12(t0)
    flw f4, 16(t0)
    flw f5, 20(t0)
    fsub.s f6, f0, f1	# x - y = 71.24
    fmul.s f7, f0, f1	# x * y = -522.402
    fdiv.s f8, f1, f2	# y / 0 = -Infinity
    fdiv.s f9, f2, f2	# 0 / 0 = NotaNumber
    fdiv.s f10, f3, f4	# +Infinity / -Infinity = NotaNumber
    fadd.s f11, f3, f4	# +Infinity + -Infinity = NotaNumber
    fadd.s f12, f0, f5	# x + (NotaNumber) = NotaNumber

    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
x:		.word	0x427BC28F
y:		.word	0xC104CCCD
Zero:		.word	0x00000000
pos_inf:	.word	0x7F800000
neg_inf:	.word	0xFF800000
nan:		.word	0xFFC00000



#----------------------- End of File ---------------------#
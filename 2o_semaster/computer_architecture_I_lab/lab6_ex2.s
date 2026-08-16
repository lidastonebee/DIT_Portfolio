    .text
    .globl __start

__start:

    # Calculating the sum of the first 32-bits and the carry
#-------------------------------------------------------------#  
    la a0, numbers
    lw t0, 0(a0)            
    lw t1, 8(a0)            
    li s1, 1                
    li s5, 32               
    addi sp, sp, -4	# Adding space for the address of the first half of the first number
    sw a0, 0(sp)
    addi a0, a0, 16	# Moving into the first half of the sum        

loop1:
    addi s5, s5, -1
    andi t3, t0, 1
    andi t4, t1, 1
    and t5, t3, t4
    li s3, 1
    bne t5, s1, continue_1
    li s3, 0

continue_1:
    sb s3, 0(a0)	# Store byte by byte
    addi a0, a0, 1

    li s4, 0                
    or t6, t3, t4
    bne t6, s1, continue_2
    li s4, 1

continue_2:
    srli t0, t0, 1
    srli t1, t1, 1
    bnez s5, loop1

#-------------------------------------------------------------#  

    # Calculating the sum of the last 32-bits and the carry
#-------------------------------------------------------------#  
    lw a0, 0(sp)	# Reload the first adress
    addi sp, sp, 4	# Retore stack pointer
    lw t0, 4(a0)            
    lw t1, 12(a0)           
    li s1, 1
    li s5, 32
    li s6, 31               
    addi a0, a0, 20 	# Moving into the second half of the sum         

loop2:
    addi s5, s5, -1
    andi t3, t0, 1
    andi t4, t1, 1
    and t5, t3, t4
    li s3, 1
    bne t5, s1, next_1
    li s3, 0

next_1:
    bne s5, s6, next	# Condition for the 32nd bit
    xor s3, s3, s4	# Add the carry in the fisrt bit of the second half of the number

next:
    sb s3, 0(a0)
    addi a0, a0, 1

    li s4, 0
    or t6, t3, t4
    bne t6, s1, next_2
    li s4, 1

next_2:
    srli t0, t0, 1
    srli t1, t1, 1
    bnez s5, loop2

    li a7, 10
    ecall

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
    
numbers:
    .word -1	# number A (low bytes)
    .word 0	# number A (high bytes)
    .word 0	# number B (low bytes)
    .word -1	# number B (high bytes)
    .word 0	# result S (low bytes)
    .word 0	# result S (high bytes)

#----------------------- End of File ---------------------#
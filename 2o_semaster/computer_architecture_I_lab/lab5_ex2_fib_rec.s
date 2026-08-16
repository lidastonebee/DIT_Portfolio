    .text
    .globl __start
__start:
    li s0, 8                  # number of terms to compute
    li s1, 0                    # index of current term
    la s2, fib_results
main_loop:
    mv a0, s1                   # compute fib(s1)
    jal fib_rec
    sw a1, 0(s2)                # store result in fib_results[s1]
    
    # Print the result
    mv a0, a1                 # move result to a0 for print
    li a7, 1                  # syscall: print_int
    ecall

    # Print new line
    li a0, 10                 # ASCII για '\n'
    li a7, 11                 # syscall: print_char
    ecall

    
    addi s2, s2, 4              # increment pointer to next result
    addi s1, s1, 1              # increment index
    bne s0, s1, main_loop       # loop until all terms are computed

exit:
    li a7, 10
    ecall


fib_rec:
    addi sp, sp, -16        
    sw a0, 0(sp)            
    sw ra, 4(sp)            
    sw s0, 8(sp)            

    li t0, 1
    bgt a0, t0, prev_term	

    
    add a1, a0, zero
    lw a0, 0(sp)
    lw ra, 4(sp)
    lw s0, 8(sp)     
    addi sp, sp, 16
    jalr ra

prev_term:
    addi a0, a0, -1
    jal fib_rec
    add s0, a1, zero                

    lw a0, 0(sp)
    addi a0, a0, -2
    jal fib_rec
    add a1, s0, a1           

    lw a0, 0(sp)
    lw ra, 4(sp)
    lw s0, 8(sp)     
    addi sp, sp, 16
    jalr ra

                    


    .data
fib_results:   .space 160   # space for first 40 terms of fib sequence

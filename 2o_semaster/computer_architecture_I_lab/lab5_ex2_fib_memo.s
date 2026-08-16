    .text
    .globl __start
__start:
    li s0, 40                     # number of terms to compute
    li s1, 2                        # index of current term
    li s2, 1                        # const value 1
    la s3, fib_results
    sw zero, 0(s3)                  # store fib(0) in fib_results[0]
    sw s2, 4(s3)                    # store fib(1) in fib_results[1]
main_loop:
    mv a0, s1                       # compute fib(s1)
    jal fib_memo
    addi s1, s1, 1                  # increment index
    bne s0, s1, main_loop           # loop until all terms are computed

exit:
    li a7, 10
    ecall


fib_memo:
    lw t0, 0(s3)
    addi s3, s3, 4
    lw t1, 0(s3)
    add t0, t0, t1
    addi s3, s3, 4
    sw t0, 0(s3)
    addi s3, s3, -4
    
    jalr ra
     


    .data
fib_results:   .space 160           # space for first 40 terms of fib sequence    

    

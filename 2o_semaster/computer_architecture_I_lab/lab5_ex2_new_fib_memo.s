    .text
    .globl __start
__start:
    li s0, 40                    # number of terms to compute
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
    addi sp, sp, -16
    sw ra, 0(sp)
    sw s0, 4(sp)
    sw s1, 8(sp)

    mv s0, a0
    li t0, 1
    ble s0, t0 return
    la t1, fib_results
    slli t2, s0, 2
    add s1, t1, t2
    lw a0, 0(s1)          

    bne a0, zero, return  

    addi a0, s0, -1
    jal fib_memo
    mv t3, a0             

   
    addi a0, s0, -2
    jal fib_memo

    add a0, t3, a0         
    sw a0, 0(s1)           
   
return:
    lw ra, 0(sp)
    lw s0, 4(sp)
    lw s1, 8(sp)
    addi sp, sp, 16
    jr ra



    .data
fib_results:   .space 160           # space for first 40 terms of fib sequence    

    
    

    .text
    .globl __start
__start:
    li s0, 10                  # number of terms to compute
    li s1, 0                    # index of current term
    la s2, fib_results
main_loop:
    mv a0, s1                   # compute fib(s1)
    jal fib_rec
    sw a0, 0(s2)                # store result in fib_results[s1]
    
    # Print the result
    li a7, 1                  # syscall: print_int
    ecall

    # Print new line
    li a0, 10                 # ASCII for'\n'
    li a7, 11                 # syscall: print_char
    ecall

    
    addi s2, s2, 4              # increment pointer to next result
    addi s1, s1, 1              # increment index
    bne s0, s1, main_loop       # loop until all terms are computed

exit:
    li a7, 10
    ecall


fib_rec:
    addi sp, sp, -12
    sw ra, 0(sp)
    sw s0, 4(sp)
    sw s1, 8(sp)

    
    li t1, 1
    ble a0, t1 return	

    mv s0, a0
    addi a0, s0, -1
    jal ra fib_rec
    mv s1, a0             

   
    addi a0, s0, -2
    jal ra fib_rec

    add a0, s1, a0           

return:
    lw ra, 0(sp)
    lw s0, 4(sp)
    lw s1, 8(sp)
    addi sp, sp, 12
    jr ra

                    


    .data
fib_results:   .space 160   # space for first 40 terms of fib sequence

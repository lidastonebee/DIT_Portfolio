    .text
        .globl __start
__start:
    la t0, n
    flw ft0, 0(t0)          # ft0 = n
    la t1, number_1
    flw ft1, 0(t1)
    la t2, number_0
    flw ft4, 0(t2)    
    fadd.s ft2, ft1, ft4    # ft2 index i=1..n
    fadd.s ft3, ft1, ft4    # ft3 contains i!
loop: 
    fmul.s ft2, ft2, ft3
    fmv.s fa0, ft3
    li a7, 2
    ecall                   # display i
    la a0, msg1
    li a7, 4
    ecall                   # display "! is :"
    fmv.s fa0, ft2
    li a7, 2
    ecall                   # display i!
    la a0, endl
    li a7, 4
    ecall                   # print end of line
    fadd.s ft3, ft3, ft1    # i=i+1 
    fle.s t3, ft3, ft0      
    bne t3, zero, loop      # repeat if i<=n 
    li a7, 10               # exit
    ecall


    .data
n:      .float  30
msg1:   .asciz "! is :"
endl:   .asciz "\n"
number_1: .float 1.0
number_0: .float 0.0
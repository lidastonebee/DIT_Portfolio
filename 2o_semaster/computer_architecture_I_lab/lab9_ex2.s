    .org 0x200
    .text
    .globl _start

_start:
    auipc x8, 0x0
    nop
    nop
    addi x8, x8, 512
    auipc x9, 0x0
    nop 
    nop
    addi x9, x9, 632
    lui x18, 0x0
    nop 
    nop
    addi x18, x18, 32
    lui x19, 0x0
    nop 
    nop
    addi x19, x19, 0
    lui x20, 0x0
    nop 
    nop
    addi x20, x20, 0
loop:
    slli t0, s3, 2          # offset = index*4  
    nop
    nop
    add t1, s0, t0          # &vector0[index]
    nop
    nop 
    lw s5, 0(t1)
    add t2, s1, t0          # &vector1[index]
    nop
    nop
    lw s6, 0(t2)
    nop
    nop
    mul s7, s5, s6          # vector0[index] * vector1[index]
    nop
    nop
    add s4, s4, s7
    addi s3, s3, 1
    nop
    nop
    bne s3, s2, loop
exit:
    ebreak




    .org 0x400
    .data
vector0:    .word    1, 0, 1, 0, 1, 0, 1, 0, 1, 0
            .word    1, 0, 1, 0, 1, 0, 1, 0, 1, 0
            .word    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0
vector1:    .word    0, 0, 1, 0, 0, 0, 1, 0, 0, 0
            .word    1, 0, 0, 0, 1, 0, 0, 0, 1, 0
            .word    0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0
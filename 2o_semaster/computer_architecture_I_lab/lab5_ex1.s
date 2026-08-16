    .text
    .globl __start
__start:
    la a0, input_str
    li a1, 21               # maximum input length + 1
    jal read_str
    li a1, ' '              # delimiter
    la a2, A
    li s0, 0
    li s1, 20               # maximum input length
    mv s2, a0
    li s3, -1               # the smaller index - 1
    jal find
    jal print_endl
    beqz a1, split_end      # just print the string if no delimiter found

split:
    bgt s0, s1, split_end   # characters count
    lw s4, 0(a2)
    blt s4, s3, split_end   # end loop if current index is smaller than the last one
    mv s3, s4               # store the last index
    add s5, s4, s2          # string address + index
    sb zero, 0(s5)
    jal print_str           # a0 contains the address of a portion of a string
    jal print_endl
    addi a0, s5, 1          # (string address + index) + 1
    addi a2, a2, 4
    addi s0, s0, 1
    j split

split_end:
    jal print_str
    jal print_endl
    j exit 

find:
	addi sp, sp, -24
        sw a0, 0(sp)
        sw a1, 4(sp)
        sw a2, 8(sp)
        sw s6, 12(sp)
        sw s7, 16(sp)
        sw s8, 20(sp)

        
loop:   lbu s6, 0(a0)
        bne s6, a1, cont
        sw s8, 0(a2)
        addi a2, a2, 4
        addi s7, s7, 1
cont:         
        addi a0, a0, 1
        addi s8, s8, 1
        bne s6, zero, loop
       
        mv a1, s7
        lw s8, 20(sp)                
        lw s7, 16(sp)
        lw s6, 12(sp)
        lw a2, 8(sp)
        #lw a1, 4(sp)
        lw a0, 0(sp)
        addi sp, sp, 24
        jalr ra

read_str:
    li a7, 8
    ecall
    jr ra


print_str:
    li a7, 4
    ecall
    jr ra

print_endl:
    addi sp, sp, -8
    sw a0, 4(sp)
    sw ra, 0(sp)

    la a0, endl
    jal print_str

    lw ra, 0(sp)
    lw a0, 4(sp)
    addi sp, sp, 8
    jr ra    

exit:
    li a7, 10
    ecall    


    .data
input_str:      .space 21
A:              .word  0, 0, 0, 0, 0
                .word  0, 0, 0, 0, 0
                .word  0, 0, 0, 0, 0
                .word  0, 0, 0, 0, 0
                .word  0, 0, 0, 0, 0
endl:           .asciz "\n"

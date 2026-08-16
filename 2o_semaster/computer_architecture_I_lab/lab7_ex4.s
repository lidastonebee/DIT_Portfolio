    .text
    .globl __start

__start:
    la t0, num1
    lw t1, 0(t0)            # Load num1 into t1
    lw t2, 4(t0)            # Load num2 into t2
    
    srli s0, t1, 31	    # Isolating sign of num1
    slli s1, t1, 1
    srli s1, s1, 24	    # Isolating exponent of num1
    slli s2, t1, 9
    srli s2, s2, 9	    # Isolating fraction of num1
    srli s3, t2, 31	    # Isolating sign of num2
    slli s4, t2, 1
    srli s4, s4, 24	    # Isolating exponent of num2
    slli s5, t2, 9
    srli s5, s5, 9	    # Isolating fraction of num2
    bgt s0, s3, skip	    # if (neg < pos), t3 => 1
    blt s0, s3, skip2	    # if (neg > pos), t3 => 0
    and t4, s0, s3          # t4 = 1 αν και οι δύο αρνητικοί
    # Checking the signe of the numbers
    bne t4, zero, negative_case
    blt s1, s4, skip        # if (exp1 < exp2), t3 => 1
    bgt s1, s4, skip2       # if (exp1 > exp2), t3 => 0
    blt s2, s5, skip        # if (frac1 < frac2), t3 => 1
    bge s2, s5, skip2       # if (frac1 >= frac2), t3 => 0
    j skip2

negative_case:              # Case when both numbers are negative, we just reverse the condition
    bgt s1, s4, skip        # if (exp1 > exp2), t3 => 1
    blt s1, s4, skip2       # if (exp1 < exp2), t3 => 0
    bgt s2, s5, skip        # if (frac1 > frac2), t3 => 1
    ble s2, s5, skip2       # if (frac1 < frac2), t3 => 0
    j skip2
 
skip: addi t3, zero, 1
      j End
      
skip2: addi t3, zero, 0
       j End

End:    li a7, 10
        ecall


    .data
num1:   .word 0xC0000000#0xC0200000
num2:   .word 0x41200000#0xC1700000

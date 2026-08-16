    # Name and general description of the program

#---------------------- text segment ---------------------#

    .text              # Program code goes in this section
    .globl __start

__start:               # Execution starts here



    # Your program code goes here...
beginning:    
   la a0, first
   addi a7, zero, 4
   ecall 
   add t0, zero, zero
   addi a7, zero, 5
   ecall
   beq a0, zero, exit
   blt a0, zero, message
loop:   
   srli a0, a0, 1
   addi t0, t0, 1
   bne a0, zero, loop
   addi t0, t0, -1
   add a0, t0, zero
   addi a7, zero, 1
   ecall
   la a0, new_line
   addi a7, zero, 4
   ecall
   j beginning   
   
message: 
   la a0, print
   addi a7, zero, 4
   ecall
   la a0, new_line
   addi a7, zero, 4
   ecall
   j beginning  
         
exit:    
    li  a7, 10         # Done, terminate program
    ecall              # au revoir...

   

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
first: .asciz "Please enter an integer number:"    
print: .asciz "You enter invalid number!"
new_line: .asciz "\n"




#----------------------- End of File ---------------------#

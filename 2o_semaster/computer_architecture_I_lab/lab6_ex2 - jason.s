    .text
    .globl __start

__start:


			la t0, Numbers
			lw s0, 0(t0)
			lw s1, 8(t0)
			add t1, s0, s1		# Άθροισμα 32 χαμηλότερων bit
			srli s0, s0, 31		# Υπολογισμός 32ου κρατουμένου, Απομόνωση 31ου bit του A
			srli s1, s1, 31									  # Απομόνωση 31ου bit του B
			srli s4, t1, 31									  # Απομόνωση 31ου bit του S
			bne s4, zero, Sum_eq_1							  # Υπολογισμός σύμφωνα με τον πίνακα αληθείας
			or s3, s0, s1
			j Exit
Sum_eq_1: 	and s3, s0, s1

Exit:		lw s0, 4(t0)
			lw s1, 12(t0)
			add t2, s0, s1		# Άθροισμα 32 υψηλότερων bit
			add t2, t2, s3		# Προσθέτουμε και το κρατούμενο!
			sw t1, 16(t0)
			sw t2, 20(t0)
			li  a7, 10      
			ecall

#---------------------- data segment ---------------------#

    .data   # Data declarations go in this section.
    
Numbers:
    .word -1	# number A (low bytes)
    .word 2147483647	# number A (high bytes)
    .word 1	# number B (low bytes)
    .word 0	# number B (high bytes)
    .word 0	# result S (low bytes)
    .word 0	# result S (high bytes)

#----------------------- End of File ---------------------#

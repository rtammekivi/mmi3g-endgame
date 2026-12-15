	.file	"libgcc1.S"
	.global	__set_fpscr
	.type	__set_fpscr,@function
__set_fpscr:
	lds	r4,fpscr
	mov.l	.L_set_fpscr_L1,r1
	swap.w	r4,r0
	or	#24,r0
	xor	#16,r0
	swap.w	r0,r3
	mov.l	r3,@(4,r1)
	xor	#8,r0
	swap.w	r0,r2
	rts
	mov.l	r2,@r1
	.align	2
.L_set_fpscr_L1:
	.long	__fpscr_values
	.size	__set_fpscr,.-__set_fpscr
	.comm	__fpscr_values,8,4

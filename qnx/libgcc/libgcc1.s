	.file	"libgcc1.S"
	.text
	.global	__set_fpscr
	.type	__set_fpscr,@function
__set_fpscr:
	lds	r4,fpscr
	mov.l	__set_fpscr_L1,r1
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
__set_fpscr_L1:
	.long	__fpscr_values
	.size	__set_fpscr,.-__set_fpscr
	.data
	.align	2
	.global	__fpscr_values
	.type	__fpscr_values,@object
	.size	__fpscr_values,8
__fpscr_values:
	.long	0x40000
	.long	0xc0000

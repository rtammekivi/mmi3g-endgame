	.file	"libgcc1.S"
	.global	__udivsi3_i4
__udivsi3_i4:
	mov	#1,r1
	cmp/hi	r1,r5
	bf	trivial
	rotr	r1
	xor	r1,r4
	lds	r4,fpul
	mova	L1,r0
	fmov.s	@r0+,fr5
	fmov.s	@r0,fr4
	float	fpul,dr0
	xor	r1,r5
	lds	r5,fpul
	float	fpul,dr2
	fadd	dr4,dr0
	fadd	dr4,dr2
	fdiv	dr2,dr0
	rts
	ftrc	dr0,fpul

trivial:
	rts
	lds	r4,fpul

	.align	2
L1:
	.double	2147483648

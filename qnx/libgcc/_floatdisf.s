	.file	"libgcc2.c"
	.text
	.align 5
	.global	__floatdisf
	.type	__floatdisf, @function
__floatdisf:
	mov.l	.L10,r1
	mov	r4,r3
	clrt
	mov	r4,r6
	mov.l	@(4,r1),r2
	mov	r5,r4
	mov.l	@r1,r1
	mov	r5,r7
	mov.l	r14,@-r15
	subc	r1,r3
	mov.l	.L11,r1
	subc	r2,r4
	mov.l	@(4,r1),r2
	mov.l	@r1,r1
	sts.l	pr,@-r15
	cmp/eq	r2,r4
	bf/s	.Ldi1
	cmp/hi	r2,r4
	cmp/hi	r1,r3
.Ldi1:
	mov	r15,r14
	bf	.L2
	mov.w	.L12,r3
	mov	#0,r2
	tst	r2,r2
	mov	r6,r1
	and	r3,r1
	bt	.L8
.L7:
	bt	.L2
	mov.w	.L13,r3
	mov	r6,r1
	and	r3,r1
	mov.w	.L14,r3
	or	r3,r1
	mov	r1,r6
.L2:
	lds	r7,fpul
	cmp/pz	r6
	mova	.L15,r0
	fmov.s	@r0+,fr3
	fmov.s	@r0+,fr2
	float	fpul,dr4
	lds	r6,fpul
	float	fpul,dr6
	fmul	dr2,dr4
	fmul	dr2,dr4
	bf	.L9
	fadd	dr6,dr4
	fcnvds	dr4,fpul
	fsts	fpul,fr0
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	rts
	nop
	.align 5
.L9:
	mova	.L16,r0
	fmov.s	@r0+,fr3
	fmov.s	@r0+,fr2
	fadd	dr2,dr6
	fadd	dr6,dr4
	fcnvds	dr4,fpul
	fsts	fpul,fr0
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	rts
	nop
	.align 5
.L8:
	tst	r1,r1
	bra	.L7
	nop
	.align 1
.L12:
	.short	2047
.L13:
	.short	-2048
.L14:
	.short	2048
	.align 2
.L10:
	.long	.LC0
.L11:
	.long	.LC1
	.align 2
.L15:
	.long	0
	.long	1089470464
.L16:
	.long	0
	.long	1106247680
	.size	__floatdisf, .-__floatdisf
	.section	.rodata
	.align 2
.LC0:
	.long	1
	.long	-2097152
.LC1:
	.long	-2
	.long	4194303
	.ident	"GCC: (GNU) 3.4.4"

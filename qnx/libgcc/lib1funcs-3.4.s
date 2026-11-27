	.file	"/home/sysbuild/bdevereaux/cvs/tools/gcc-3.4/win32-x86-o-ntosh/../gcc/config/sh/lib1funcs.asm"
	.file	"/home/sysbuild/bdevereaux/cvs/tools/gcc-3.4/win32-x86-o-ntosh/gcc//"
	.file	"<built-in>"
	.file	"<command line>"
	.file	"/home/sysbuild/bdevereaux/cvs/tools/gcc-3.4/win32-x86-o-ntosh/../gcc/config/sh/lib1funcs.asm"

	.ifdef	L_movstr_i4
	.text
	.global	__movstr_i4_even
	.global	__movstr_i4_odd
	.global	__movstrSI12_i4

	.type	__movstr_i4_even,@function
	.type	__movstr_i4_odd,@function
	.type	__movstrSI12_i4,@function

	.p2align	5
L_movstr_2mod4_end:
	mov.l	r0,@(16,r4)
	rts
	mov.l	r1,@(20,r4)

	.p2align	2

__movstr_i4_even:
	mov.l	@r5+,r0
	bra	L_movstr_start_even
	mov.l	@r5+,r1

__movstr_i4_odd:
	mov.l	@r5+,r1
	add	#-4,r4
	mov.l	@r5+,r2
	mov.l	@r5+,r3
	mov.l	r1,@(4,r4)
	mov.l	r2,@(8,r4)

L_movstr_loop:
	mov.l	r3,@(12,r4)
	dt	r6
	mov.l	@r5+,r0
	bt/s	L_movstr_2mod4_end
	mov.l	@r5+,r1
	add	#16,r4
L_movstr_start_even:
	mov.l	@r5+,r2
	mov.l	@r5+,r3
	mov.l	r0,@r4
	dt	r6
	mov.l	r1,@(4,r4)
	bf/s	L_movstr_loop
	mov.l	r2,@(8,r4)
	rts
	mov.l	r3,@(12,r4)

.Lfe___movstr_i4_even:	.size	__movstr_i4_even,.Lfe___movstr_i4_even-__movstr_i4_even
.Lfe___movstr_i4_odd:	.size	__movstr_i4_odd,.Lfe___movstr_i4_odd-__movstr_i4_odd

	.p2align	4
__movstrSI12_i4:
	mov.l	@r5,r0
	mov.l	@(4,r5),r1
	mov.l	@(8,r5),r2
	mov.l	r0,@r4
	mov.l	r1,@(4,r4)
	rts
	mov.l	r2,@(8,r4)

.Lfe___movstrSI12_i4:	.size	__movstrSI12_i4,.Lfe___movstrSI12_i4-__movstrSI12_i4
	.endif

	.ifdef	L_udivsi3_i4
	.global	__udivsi3_i4
	.type	__udivsi3_i4,@function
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

.Lfe___udivsi3_i4:	.size	__udivsi3_i4,.Lfe___udivsi3_i4-__udivsi3_i4
	.endif

	.ifdef	L_sdivsi3_i4
	.global	__sdivsi3_i4
	.type	__sdivsi3_i4,@function
__sdivsi3_i4:
	lds	r4,fpul
	float	fpul,dr0
	lds	r5,fpul
	float	fpul,dr2
	fdiv	dr2,dr0
	rts
	ftrc	dr0,fpul

.Lfe___sdivsi3_i4:	.size	__sdivsi3_i4,.Lfe___sdivsi3_i4-__sdivsi3_i4
	.endif

	.ifdef	L_set_fpscr
	.global	__set_fpscr
	.type	__set_fpscr,@function
__set_fpscr:
	lds	r4,fpscr
	.ifdef	__PIC__
	mov.l	r12,@-r15
	mova	.L_set_fpscr_L0,r0
	mov.l	.L_set_fpscr_L0,r12
	add	r0,r12
	mov.l	.L_set_fpscr_L1,r0
	mov.l	@(r0,r12),r1
	mov.l	@r15+,r12
	.else
	mov.l	.L_set_fpscr_L1,r1
	.endif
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
	.ifdef	__PIC__
.L_set_fpscr_L0:
	.long	_GLOBAL_OFFSET_TABLE_
.L_set_fpscr_L1:
	.long	__fpscr_values@GOT
	.else
.L_set_fpscr_L1:
	.long	__fpscr_values
	.endif
	.size	__set_fpscr,48

	.data
	.align	2
	.global	__fpscr_values
	.type	__fpscr_values,@object
	.size	__fpscr_values,8
__fpscr_values:
	.long	0x40000
	.long	0xc0000
	.endif

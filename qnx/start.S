	.text
	.global	_start
	.type	_start,@function
_start:
	mov.l	r0,@-r15
	mov.l	.Lfpscr,r4
	lds	r4,fpscr
	mov.l	@(4,r15),r4
	mov	r15,r5
	add	#8,r5
	mov	r4,r1
	shll2	r1
	mov	#4,r6
	add	r1,r6
	add	r5,r6
	mov	r6,r7
1:	mov.l	@r7,r1
	tst	r1,r1
	bf/s	1b
	add	#4,r7
	mov	r4,r10
	mov	r5,r11
	mov	r6,r12
	mov.l	.Linit,r0
	jsr	@r0
	nop
	mov	r10,r4
	mov	r11,r5
	mov.l	.Lmain,r0
	jsr	@r0
	mov	r12,r6
	mov.l	.Lexit,r1
	jmp	@r1
	mov	r0,r4
	.align	2
.Lfpscr:	.long	0xc0000
.Linit:	.long	_init_libc
.Lmain:	.long	main
.Lexit:	.long	exit

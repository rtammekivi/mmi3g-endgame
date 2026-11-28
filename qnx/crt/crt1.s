	.file	"/home/osbuild/cvs/lib/c/startup/sh/crt1.S"
	.section .note,"a",@note
	.align	4
	.text
	.global	_start
	.type	_start,@function
_start:
	mov.l	start_2,r1
	mov.l	start_3,r4
	jsr	@r1
	mov.l	r0,@-r15
	mov	r15,r5
	mov.l	@(4,r15),r4
	add	#8,r5
	mov.l	start_4,r0
	mov	r4,r1
	mov	#4,r6
	shll2	r1
	mov	r4,r10
	add	r1,r6
	mov	r5,r11
	add	r5,r6
	mov.l	start_5,r8
	mov	r6,r7
	mov.l	start_6,r9
1:
	mov.l	@r7,r1
	tst	r1,r1
	bf.s	1b
	add	#4,r7
	jsr	@r0
	mov	r6,r12
	tst	r8,r8
	bt	t1
	jsr	@r8
	nop
t1:
	mov.l	start_7,r4
	mov.l	start_9,r13
	tst	r4,r4
	bt	t2
	jsr	@r9
	nop
t2:
	sub	r0,r0
	mov.l	start_1,r1
	mov	r10,r4
	mov	r11,r5
	mov.l	r0,@r13
	jsr	@r1
	mov	r12,r6
	mov.l	start_8,r1
	jmp	@r1
	mov	r0,r4
	.align	2
start_2:
	.long	__set_fpscr
start_3:
	.long	0xc0000
start_4:
	.long	_init_libc
start_5:
	.long	_init
start_6:
	.long	atexit
start_7:
	.long	_fini
start_9:
	.long	errno
start_1:
	.long	main
start_8:
	.long	exit
	.size	_start,.-_start

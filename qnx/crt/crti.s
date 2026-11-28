	.file	"/home/osbuild/cvs/lib/c/startup/sh/crti.S"
	.section .init,"ax",@progbits
	.global	_init
	.type	_init,@function
_init:
	mov.l	r14,@-r15
	mov.l	r12,@-r15
	sts.l	pr,@-r15
	mov.l	__got1,r12
	mova	__got1,r0
	add	r0,r12
	bra	1f
	nop
	.align	2
__got1:
	.long	_GLOBAL_OFFSET_TABLE_
1:
	.section .fini,"ax",@progbits
	.global	_fini
	.type	_fini,@function
_fini:
	mov.l	r14,@-r15
	mov.l	r12,@-r15
	sts.l	pr,@-r15
	mov.l	__got2,r12
	mova	__got2,r0
	add	r0,r12
	bra	1f
	nop
	.align	2
__got2:
	.long	_GLOBAL_OFFSET_TABLE_
	.align	5
1:

	.file	"/home/osbuild/cvs/lib/c/startup/sh/crtn.S"
	.section .note,"a",@note
	.align	4
	.section .init,"ax",@progbits
	mov	r15,r14
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r12
	rts
	mov.l	@r15+,r14
	.section .fini,"ax",@progbits
	.ifndef	SHARED
	nop
	.endif
	mov	r15,r14
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r12
	rts
	mov.l	@r15+,r14

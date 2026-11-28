	.data
	.align	2
	.type	p.3,@object
	.size	p.3,4
p.3:
	.long	__DTOR_LIST__+4
	.ifdef	SHARED
	.type	__dso_handle,@object
	.size	__dso_handle,4
__dso_handle:
	.long	__dso_handle
	.global	__dso_handle
	.hidden	__dso_handle
	.global	__set_fpscr
	.endif
	.section .fini,"ax",@progbits
	.ifdef	SHARED
	.align	5
	.endif
	.type	__do_global_dtors_aux,@function
__do_global_dtors_aux:
	mov.l	r8,@-r15
	mov.l	r12,@-r15
	sts.l	pr,@-r15
	mova	.Lgot,r0
	mov.l	.Lgot,r12
	add	r0,r12
	mov.l	.Lp,r0
	mov.l	@(r0,r12),r1
	mov.l	@r1,r1
	tst	r1,r1
	bt.s	.Ldone
	mov	r0,r8
	mov	r8,r0
.Lloop:
	mov.l	@(r0,r12),r1
	add	#4,r1
	mov.l	r1,@(r0,r12)
	add	#-4,r1
	mov.l	@r1,r1
	jsr	@r1
	nop
	mov	r8,r0
	mov.l	@(r0,r12),r1
	mov.l	@r1,r1
	tst	r1,r1
	bf	.Lloop
.Ldone:
	lds.l	@r15+,pr
	mov.l	@r15+,r12
	mov.l	@r15+,r8
	bra	.Lend
	nop
	.align	2
.Lgot:
	.long	_GLOBAL_OFFSET_TABLE_
.Lp:
	.long	p.3@GOTOFF
.Lend:
	.section .ctors,"aw",@progbits
	.align	2
	.type	__CTOR_LIST__,@object
	.size	__CTOR_LIST__,4
__CTOR_LIST__:
	.long	0xffffffff
	.section .dtors,"aw",@progbits
	.align	2
	.type	__DTOR_LIST__,@object
	.size	__DTOR_LIST__,4
__DTOR_LIST__:
	.long	0xffffffff

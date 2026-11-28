	.data
	.align	2
	.type	p.3,@object
	.size	p.3,4
p.3:
	.long	__CTOR_END__-4
	.section .init,"ax",@progbits
	.type	__do_global_ctors_aux,@function
__do_global_ctors_aux:
	mov.l	r8,@-r15
	mov.l	r12,@-r15
	sts.l	pr,@-r15
	mova	.Lgot,r0
	mov.l	.Lgot,r12
	add	r0,r12
	mov.l	.Lp,r2
	mov	r2,r0
	mov.l	@(r0,r12),r1
	mov.l	@r1,r0
	cmp/eq	#-1,r0
	bt.s	.Ldone
	mov	r2,r8
	mov	r8,r0
.Lloop:
	mov.l	@(r0,r12),r1
	mov.l	@r1,r1
	jsr	@r1
	nop
	mov	r8,r0
	mov.l	@(r0,r12),r1
	add	#-4,r1
	mov.l	r1,@(r0,r12)
	mov.l	@r1,r0
	cmp/eq	#-1,r0
	bf.s	.Lloop
	mov	r8,r0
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
	.type	__CTOR_END__,@object
	.size	__CTOR_END__,4
__CTOR_END__:
	.long	0x0
	.section .dtors,"aw",@progbits
	.align	2
	.type	__DTOR_END__,@object
	.size	__DTOR_END__,4
__DTOR_END__:
	.long	0x0

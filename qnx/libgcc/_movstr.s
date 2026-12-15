	.file	"libgcc1.S"
	.text
done:
	add	#64,r5
	mova	__movstrSI0,r0
	shll2	r6
	add	r6,r0
	jmp	@r0
	add	#64,r4
	.align	4
	.global	__movstrSI64
__movstrSI64:
	mov.l	@(60,r5),r0
	mov.l	r0,@(60,r4)
	.global	__movstrSI60
__movstrSI60:
	mov.l	@(56,r5),r0
	mov.l	r0,@(56,r4)
	.global	__movstrSI56
__movstrSI56:
	mov.l	@(52,r5),r0
	mov.l	r0,@(52,r4)
	.global	__movstrSI52
__movstrSI52:
	mov.l	@(48,r5),r0
	mov.l	r0,@(48,r4)
	.global	__movstrSI48
__movstrSI48:
	mov.l	@(44,r5),r0
	mov.l	r0,@(44,r4)
	.global	__movstrSI44
__movstrSI44:
	mov.l	@(40,r5),r0
	mov.l	r0,@(40,r4)
	.global	__movstrSI40
__movstrSI40:
	mov.l	@(36,r5),r0
	mov.l	r0,@(36,r4)
	.global	__movstrSI36
__movstrSI36:
	mov.l	@(32,r5),r0
	mov.l	r0,@(32,r4)
	.global	__movstrSI32
__movstrSI32:
	mov.l	@(28,r5),r0
	mov.l	r0,@(28,r4)
	.global	__movstrSI28
__movstrSI28:
	mov.l	@(24,r5),r0
	mov.l	r0,@(24,r4)
	.global	__movstrSI24
__movstrSI24:
	mov.l	@(20,r5),r0
	mov.l	r0,@(20,r4)
	.global	__movstrSI20
__movstrSI20:
	mov.l	@(16,r5),r0
	mov.l	r0,@(16,r4)
	.global	__movstrSI16
__movstrSI16:
	mov.l	@(12,r5),r0
	mov.l	r0,@(12,r4)
	.global	__movstrSI12
__movstrSI12:
	mov.l	@(8,r5),r0
	mov.l	r0,@(8,r4)
	.global	__movstrSI8
__movstrSI8:
	mov.l	@(4,r5),r0
	mov.l	r0,@(4,r4)
	.global	__movstrSI4
__movstrSI4:
	mov.l	@(0,r5),r0
	mov.l	r0,@(0,r4)
__movstrSI0:
	rts
	nop

	.align	4

	.global	__movstr
__movstr:
	mov.l	@(60,r5),r0
	mov.l	r0,@(60,r4)
	mov.l	@(56,r5),r0
	mov.l	r0,@(56,r4)
	mov.l	@(52,r5),r0
	mov.l	r0,@(52,r4)
	mov.l	@(48,r5),r0
	mov.l	r0,@(48,r4)
	mov.l	@(44,r5),r0
	mov.l	r0,@(44,r4)
	mov.l	@(40,r5),r0
	mov.l	r0,@(40,r4)
	mov.l	@(36,r5),r0
	mov.l	r0,@(36,r4)
	mov.l	@(32,r5),r0
	mov.l	r0,@(32,r4)
	mov.l	@(28,r5),r0
	mov.l	r0,@(28,r4)
	mov.l	@(24,r5),r0
	mov.l	r0,@(24,r4)
	mov.l	@(20,r5),r0
	mov.l	r0,@(20,r4)
	mov.l	@(16,r5),r0
	mov.l	r0,@(16,r4)
	mov.l	@(12,r5),r0
	mov.l	r0,@(12,r4)
	mov.l	@(8,r5),r0
	mov.l	r0,@(8,r4)
	mov.l	@(4,r5),r0
	mov.l	r0,@(4,r4)
	mov.l	@(0,r5),r0
	mov.l	r0,@(0,r4)

	add	#-16,r6
	cmp/pl	r6
	bf	done

	add	#64,r5
	bra	__movstr
	add	#64,r4

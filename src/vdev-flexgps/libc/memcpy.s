	.little
	.text
	.balign	32
.Ldest_odd:
	mov	#4,r7
	add	#-11,r3
	mov.l	@r5+,r0
	tst	r7,r6
	bt	.L2
	mov.b	r0,@r4
	add	#1,r4
	shlr8	r0
	mov.w	r0,@r4
	shlr16	r0
	mov.b	r0,@(2,r4)
	add	#3,r4
.L1:
	mov.l	@r5+,r0
.L2:
	mov.l	@r5+,r1
	cmp/hi	r4,r3
	mov.b	r0,@r4
	add	#1,r4
	shlr8	r0
	mov.w	r0,@r4
	shlr16	r0
	mov.b	r0,@(2,r4)
	mov	r1,r0
	mov.b	r0,@(3,r4)
	add	#4,r4
	shlr8	r0
	mov.w	r0,@r4
	shlr16	r0
	mov.b	r0,@(2,r4)
	bt.s	.L1
	add	#3,r4
	add	#11,r3
	cmp/eq	r4,r3
	bt	.L4
	sub	r4,r3
.L3:
	mov.b	@r5+,r0
	dt	r3
	mov.b	r0,@r4
	bf.s	.L3
	add	#1,r4
.L4:
	mov.l	@r15+,r14
	rts
	mov	r2,r0
	.balignw	32,0x0009
.Ldest_2:
	mov	#4,r7
	add	#-11,r3
	mov.l	@r5+,r0
	tst	r7,r6
	bt	.L6
	mov.w	r0,@r4
	shlr16	r0
	mov.w	r0,@(2,r4)
	add	#4,r4
.L5:
	mov.l	@r5+,r0
.L6:
	mov.l	@r5+,r1
	cmp/hi	r4,r3
	mov.w	r0,@r4
	shlr16	r0
	mov.w	r0,@(2,r4)
	mov	r1,r0
	mov.w	r0,@(4,r4)
	shlr16	r0
	mov.w	r0,@(6,r4)
	bt.s	.L5
	add	#8,r4
	add	#11,r3
	cmp/eq	r4,r3
	bt	.L8
	sub	r4,r3
.L7:
	mov.b	@r5+,r0
	dt	r3
	mov.b	r0,@r4
	bf.s	.L7
	add	#1,r4
.L8:
	mov.l	@r15+,r14
	rts
	mov	r2,r0
	.balignw	16,0x0009
	.global	memcpy
	.type	memcpy,@function
memcpy:
	mov.l	r14,@-r15
	mov	r15,r14
	mov	r6,r0
	or	r4,r0
	or	r5,r0
	tst	r6,r6
	bt.s	.L12
	tst	#3,r0
	mov	r4,r0
	add	r6,r0
	mov	#16,r1
	bt.s	.L21
	sub	r4,r5
	cmp/gt	r6,r1
	bf	.L13
	add	#-1,r5
	mov	r5,r3
	shlr	r6
	mov.b	@(r0,r5),r1
	bf.s	.L10
	add	#-1,r3
	tst	r6,r6
	bt.s	.L11
	mov.b	r1,@-r0
.L9:
	mov.b	@(r0,r5),r1
.L10:
	mov.b	@(r0,r3),r2
	dt	r6
	mov.b	r1,@-r0
	bf.s	.L9
	mov.b	r2,@-r0
.L11:
	mov.l	@r15+,r14
	rts
	nop
.L12:
	mov.l	@r15+,r14
	rts
	mov	r4,r0
.L13:
	mov	#3,r1
	tst	r1,r5
	bt.s	.L25
	mov	#64,r7
	cmp/ge	r7,r6
	bt.s	.L17
	mov	r0,r3
.L14:
	add	r4,r5
	mov	r4,r2
	mov	r5,r0
	tst	#1,r0
	bt	.L15
	mov.b	@r0+,r1
	dt	r6
	mov.b	r1,@r4
	add	#1,r4
.L15:
	tst	#2,r0
	bt	.L16
	mov.w	@r0+,r1
	add	#-2,r6
	mov.b	r1,@r4
	add	#1,r4
	shlr8	r1
	mov.b	r1,@r4
	add	#1,r4
.L16:
	mov	#1,r1
	tst	r1,r4
	bt.s	.Ldest_2
	mov	r0,r5
	bra	.Ldest_odd
	nop
.L17:
	mov.l	.Lcpu_flags,r0
	mov.l	@r0,r0
	tst	#1,r0
	bf.s	.L18
	mov	#0,r1
	mov	r5,r0
	tst	#1,r0
	bf	.L14
	add	#4,r1
.L18:
	mova	.Ljumptable,r0
	mov.l	@(r0,r1),r7
	mov	r3,r0
	tst	#1,r0
	bt.s	.L19
	add	#-1,r5
	mov.b	@(r0,r5),r1
	mov.b	r1,@-r0
.L19:
	tst	#2,r0
	bt	.L20
	mov	r5,r3
	add	#-1,r3
	mov.b	@(r0,r5),r1
	shll8	r1
	mov.b	@(r0,r3),r3
	shll8	r3
	swap.b	r3,r3
	or	r3,r1
	mov.w	r1,@-r0
.L20:
	jmp	@r7
	add	#1,r5
	.balign	4
.Ljumptable:
	.long	.Lmovua
	.long	.Lsrc_2
	.balignw	32,0x0009
.L21:
	mov	#64,r1
	cmp/gt	r6,r1
	bf.s	.L32
	add	#-4,r5
	mov	r5,r3
	shlr2	r6
	shlr	r6
	mov.l	@(r0,r5),r1
	bf.s	.L23
	add	#-4,r3
	tst	r6,r6
	bt.s	.L24
	mov.l	r1,@-r0
.L22:
	mov.l	@(r0,r5),r1
.L23:
	mov.l	@(r0,r3),r2
	dt	r6
	mov.l	r1,@-r0
	bf.s	.L22
	mov.l	r2,@-r0
.L24:
	mov.l	@r15+,r14
	rts
	nop
	.balignw	32,0x0009
.L25:
	tst	#1,r0
	bt	.L26
	add	#-1,r0
	mov.b	@(r0,r5),r1
	dt	r6
	mov.b	r1,@r0
.L26:
	tst	#2,r0
	bt	.L27
	add	#-2,r0
	mov.w	@(r0,r5),r1
	add	#-2,r6
	mov.w	r1,@r0
.L27:
	cmp/gt	r6,r7
	bf.s	.L32
	add	#-4,r5
	mov	r4,r7
	mov.l	@(r0,r5),r1
	mov	#4,r2
	add	#11,r7
	tst	r2,r6
	mov	r5,r3
	bt.s	.L29
	add	#-4,r3
	mov.l	r1,@-r0
.L28:
	mov.l	@(r0,r5),r1
.L29:
	mov.l	@(r0,r3),r2
	cmp/hi	r7,r0
	mov.l	r1,@-r0
	bt.s	.L28
	mov.l	r2,@-r0
	add	#3,r5
	cmp/eq	r0,r4
	add	#-10,r7
	bt	.L31
.L30:
	mov.b	@(r0,r5),r1
	cmp/hi	r7,r0
	bt.s	.L30
	mov.b	r1,@-r0
.L31:
	mov.l	@r15+,r14
	rts
	nop
	.balignw	32,0x0009
.L32:
	mov	r0,r3
	mov	#-32,r1
	and	r1,r3
	mov	r4,r2
	cmp/eq	r3,r0
	add	#31,r2
	bt.s	.L35
	and	r1,r2
	mov.l	@(r0,r5),r1
	tst	#4,r0
	mov	r5,r6
	add	#-4,r6
	bt.s	.L34
	add	#8,r3
	tst	#24,r0
	bt.s	.L35
	mov.l	r1,@-r0
.L33:
	mov.l	@(r0,r5),r1
.L34:
	mov.l	@(r0,r6),r7
	cmp/eq	r3,r0
	mov.l	r1,@-r0
	bf.s	.L33
	mov.l	r7,@-r0
.L35:
	mov.l	r8,@-r15
	add	r0,r5
	mov.l	r9,@-r15
	mov	r0,r1
	mov.l	r10,@-r15
	add	#-28,r5
	mov.l	r11,@-r15
.L36:
	mov.l	@(0,r5),r0
	add	#-32,r1
	mov.l	@(4,r5),r3
	mov.l	@(8,r5),r6
	mov.l	@(12,r5),r7
	mov.l	@(16,r5),r8
	mov.l	@(20,r5),r9
	mov.l	@(24,r5),r10
	mov.l	@(28,r5),r11
	movca.l	r0,@r1
	mov.l	r3,@(4,r1)
	mov.l	r6,@(8,r1)
	mov.l	r7,@(12,r1)
	mov.l	r8,@(16,r1)
	add	#-32,r5
	mov.l	r9,@(20,r1)
	cmp/eq	r2,r1
	mov.l	r10,@(24,r1)
	bf.s	.L36
	mov.l	r11,@(28,r1)
	mov	r1,r0
	mov.l	@r15+,r11
	sub	r1,r5
	mov.l	@r15+,r10
	cmp/eq	r4,r0
	bf.s	.L37
	mov.l	@r15+,r9
	bra	.L42
.L37:
	mov.l	@r15+,r8
	sub	r4,r1
	mov	#4,r2
	mov	r4,r7
	add	#28,r5
	cmp/hs	r2,r1
	bf.s	.L40
	add	#11,r7
	mov.l	@(r0,r5),r6
	tst	r2,r1
	mov	r5,r3
	bt.s	.L39
	add	#-4,r3
	cmp/hs	r2,r1
	bt.s	.L40
	mov.l	r6,@-r0
.L38:
	mov.l	@(r0,r5),r6
.L39:
	mov.l	@(r0,r3),r2
	cmp/hi	r7,r0
	mov.l	r6,@-r0
	bt.s	.L38
	mov.l	r2,@-r0
.L40:
	cmp/eq	r0,r4
	add	#-10,r7
	bt	.L42
	add	#3,r5
.L41:
	mov.b	@(r0,r5),r1
	cmp/hi	r7,r0
	bt.s	.L41
	mov.b	r1,@-r0
.L42:
	mov.l	@r15+,r14
	rts
	.balignw	32,0x0009
.Lsrc_2:
	mov	r0,r3
	mov	#-32,r1
	and	r1,r3
	mov	r4,r2
	cmp/eq	r3,r0
	add	#31,r2
	add	#-2,r5
	bt.s	.L44
	and	r1,r2
	add	#4,r3
	mov	r5,r7
	add	#-2,r7
.L43:
	mov.w	@(r0,r5),r6
	mov.w	@(r0,r7),r1
	cmp/hi	r3,r0
	mov.w	r6,@-r0
	bt.s	.L43
	mov.w	r1,@-r0
.L44:
	mov.l	r8,@-r15
	add	r0,r5
	mov.l	r9,@-r15
	mov	r0,r1
	mov.l	r10,@-r15
	add	#-30,r5
	mov.l	r11,@-r15
	mov.l	r13,@-r15
.L45:
	mov.w	@r5+,r0
	add	#-32,r1
	mov.l	@r5+,r3
	mov.l	@r5+,r6
	shll16	r0
	mov.l	@r5+,r7
	xtrct	r3,r0
	mov.l	@r5+,r8
	xtrct	r6,r3
	mov.l	@r5+,r9
	xtrct	r7,r6
	mov.l	@r5+,r10
	xtrct	r8,r7
	mov.l	@r5+,r11
	xtrct	r9,r8
	mov.w	@r5+,r13
	xtrct	r10,r9
	movca.l	r0,@r1
	xtrct	r11,r10
	mov.l	r3,@(4,r1)
	xtrct	r13,r11
	mov.l	r6,@(8,r1)
	mov.l	r7,@(12,r1)
	mov.l	r8,@(16,r1)
	add	#-64,r5
	mov.l	r9,@(20,r1)
	cmp/eq	r2,r1
	mov.l	r10,@(24,r1)
	bf.s	.L45
	mov.l	r11,@(28,r1)
	mov.l	@r15+,r13
	mov	r1,r0
	mov.l	@r15+,r11
	sub	r1,r5
	mov.l	@r15+,r10
	cmp/eq	r4,r0
	bf.s	.L46
	mov.l	@r15+,r9
	bra	.L50
.L46:
	mov.l	@r15+,r8
	add	#30,r5
	sub	r4,r1
	mov	#2,r2
	cmp/hs	r2,r1
	bf.s	.L49
	mov	r4,r7
	mov.w	@(r0,r5),r6
	add	#5,r7
	tst	r2,r1
	mov	r5,r3
	bt.s	.L48
	add	#-2,r3
	shll	r2
	cmp/hi	r1,r2
	bt.s	.L49
	mov.w	r6,@-r0
.L47:
	mov.w	@(r0,r5),r6
.L48:
	mov.w	@(r0,r3),r2
	cmp/hi	r7,r0
	mov.w	r6,@-r0
	bt.s	.L47
	mov.w	r2,@-r0
.L49:
	cmp/eq	r4,r0
	bt	.L50
	add	#1,r5
	mov.b	@(r0,r5),r1
	mov.b	r1,@-r0
.L50:
	mov.l	@r15+,r14
	rts
	nop
.Lmovua:
	add	r0,r5
	mov	r0,r3
	mov	#-32,r1
	and	r1,r0
	mov	r4,r2
	add	#31,r2
	cmp/eq	r3,r0
	and	r1,r2
	bt.s	.L52
	mov	r0,r7
.L51:
	add	#-4,r5
	movua.l	@r5,r0
	mov.l	r0,@-r3
	cmp/eq	r7,r3
	bf	.L51
.L52:
	sub	r2,r3
	sub	r3,r5
	mov	r5,r6
	mov	r2,r3
	pref	@r5
	mov	r5,r1
	add	#32,r1
.L53:
	pref	@r1
	add	#32,r1
	movua.l	@r5+,r0
	movca.l	r0,@r2
	movua.l	@r5+,r0
	mov.l	r0,@(4,r2)
	movua.l	@r5+,r0
	mov.l	r0,@(8,r2)
	movua.l	@r5+,r0
	mov.l	r0,@(12,r2)
	movua.l	@r5+,r0
	mov.l	r0,@(16,r2)
	movua.l	@r5+,r0
	mov.l	r0,@(20,r2)
	movua.l	@r5+,r0
	mov.l	r0,@(24,r2)
	movua.l	@r5+,r0
	mov.l	r0,@(28,r2)
	add	#32,r2
	cmp/eq	r2,r7
	bf	.L53
	cmp/eq	r3,r4
	bt	.L56
	mov	r3,r1
	sub	r4,r1
	mov	#3,r2
	cmp/gt	r2,r1
	bf	.L55
	shlr2	r1
.L54:
	add	#-4,r6
	movua.l	@r6,r0
	mov.l	r0,@-r3
	dt	r1
	bf	.L54
	cmp/eq	r3,r4
	bt	.L56
.L55:
	add	#-1,r6
	mov.b	@r6,r1
	mov.b	r1,@-r3
	cmp/eq	r4,r3
	bf	.L55
.L56:
	mov.l	@r15+,r14
	rts
	mov	r4,r0

	.balign	4
.Lcpu_flags:
	.long	__cpu_flags
.Lend:
	.size	memcpy,.Lend-memcpy

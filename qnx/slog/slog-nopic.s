	.little
gcc2_compiled.:
	.global	_slogfd
	.data
	.align 2
	.type	 _slogfd,@object
	.size	 _slogfd,4
_slogfd:
	.long	0x40000000
.section	.rodata
	.align 2
.LC0:
	.string	"/dev/slog"
	.text
	.align 5
	.type	 slogsend,@function
slogsend:
	mov.l	r8,@-r15
	mov	#16,r1
	mov.l	r9,@-r15
	mov.l	r10,@-r15
	mov.l	r11,@-r15
	mov.l	r12,@-r15
	mov	r4,r11
	mov.l	r13,@-r15
	mov	#0,r12
	mov.l	r14,@-r15
	sts.l	pr,@-r15
	add	#-20,r15
	mov.l	.L1,r8
	mov	r15,r14
	mov	r14,r2
	mov.l	r5,@(16,r14)
	add	#2,r2
	mov.w	r1,@r2
	mov	#0,r1
	mov.l	r6,@(4,r14)
	mov.l	r1,@(8,r14)
	mov.l	r1,@(12,r14)
	mov	#16,r1
	mov.l	r14,@r11
	mov.l	r1,@(4,r11)
	mov.l	.L2,r1
	jsr	@r1
	mov	r8,r4
	mov.l	.L3,r10
	mov.l	.L4,r13
	bra	.L5
	nop
.L6:
	mov.l	.L7,r1
	jsr	@r1
	nop
	mov	r0,r1
	mov.l	@r1,r0
	cmp/eq	#89,r0
	bt.s	.L8
	cmp/eq	#9,r0
	bf	.L9
.L8:
	mov.l	@r10,r4
	cmp/eq	r8,r4
	bt	.L10
	mov.l	.L11,r1
	jsr	@r1
	nop
	tst	r12,r12
	bf.s	.L9
	mov.l	r8,@r10
	bra	.L5
	mov	#1,r12
.L10:
	mov.l	.L12,r1
	mov.l	.L13,r4
	jsr	@r1
	mov	#1,r5
	cmp/eq	#-1,r0
	bt.s	.L9
	mov.l	r0,@r10
.L5:
	mov.l	.L14,r8
	mov.l	@r10,r4
	mov.w	.L15,r1
	cmp/eq	r8,r4
	bf	.L16
	mov	#2,r1
.L16:
	mov.w	r1,@r14
	add	#-4,r15
	mov.l	@(16,r14),r6
	mov	#0,r1
	mov	r11,r5
	mov	#0,r7
	mov.l	r1,@r15
	jsr	@r13
	add	#1,r6
	mov	r0,r9
	cmp/eq	#-1,r0
	bt.s	.L6
	add	#4,r15
.L9:
	mov.l	.L17,r1
	mov.l	.L1,r4
	jsr	@r1
	add	#20,r14
	mov	r9,r0
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	mov.l	@r15+,r13
	mov.l	@r15+,r12
	mov.l	@r15+,r11
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	rts
	mov.l	@r15+,r8
.L15:
	stc	sr,r1
.L1:
	.long	__slog_mux
.L2:
	.long	pthread_mutex_lock
.L3:
	.long	_slogfd
.L4:
	.long	MsgSendv
.L7:
	.long	__get_errno_ptr
.L11:
	.long	close
.L12:
	.long	open
.L13:
	.long	.LC0
.L14:
	.long	0x40000000
.L17:
	.long	pthread_mutex_unlock
.Lfeslogsend:
	.size	 slogsend,.Lfeslogsend-slogsend
	.align 5
	.global	slogb
	.type	 slogb,@function
slogb:
	mov.l	r14,@-r15
	sts.l	pr,@-r15
	add	#-36,r15
	mov	r15,r14
	mov	r14,r1
	mov.l	r5,@(24,r14)
	add	#24,r1
	mov	#2,r5
	mov.l	r4,@(4,r1)
	mov.l	r1,@(8,r14)
	mov	r14,r4
	mov	#12,r1
	mov.l	r7,@(20,r14)
	mov.l	r1,@(12,r14)
	add	r1,r7
	mov.l	r6,@(16,r14)
	mov.l	.L18,r1
	mov	r7,r6
	jsr	@r1
	add	#36,r14
	mov	r14,r15
	lds.l	@r15+,pr
	rts
	mov.l	@r15+,r14
.L18:
	.long	slogsend
.Lfeslogb:
	.size	 slogb,.Lfeslogb-slogb
	.align 5
	.global	slogi
	.type	 slogi,@function
slogi:
	mov.l	r8,@-r15
	mov.l	r9,@-r15
	mov.l	r10,@-r15
	mov.l	r11,@-r15
	mov	r5,r10
	mov.l	r12,@-r15
	mov	r6,r5
	mov.l	r13,@-r15
	mov.l	r14,@-r15
	mov.w	.L19,r2
	sts.l	pr,@-r15
	add	#-112,r15
	mov.w	.L20,r0
	add	#-108,r15
	mov	r2,r1
	mov	r15,r14
	add	r14,r1
	mov.l	r7,@(r0,r14)
	add	#32,r1
	fmov	fr10,@-r1
	fmov	fr11,@-r1
	fmov	fr8,@-r1
	fmov	fr9,@-r1
	fmov	fr6,@-r1
	fmov	fr7,@-r1
	add	#-8,r1
	add	#4,r1
	fmov	fr4,@r1
	fmov	fr5,@-r1
	mov	#32,r1
	cmp/hi	r1,r5
	bf.s	.L21
	mov	r4,r11
	mov.l	.L22,r1
	jsr	@r1
	nop
	mov	#22,r1
	mov.l	r1,@r0
	bra	.L23
	mov	#-1,r0
.L21:
	mov.w	.L24,r3
	add	r14,r2
	mov	r14,r0
	mov	r2,r1
	mov	#0,r6
	add	#32,r1
	mov	r3,r7
	mov	r14,r9
	add	r14,r7
	mov	r14,r8
	mov.l	r2,@(8,r7)
	cmp/ge	r5,r6
	mov.l	r1,@(12,r7)
	add	#36,r2
	mov.l	r1,@(r0,r3)
	add	#36,r9
	mov.w	.L25,r1
	add	#24,r8
	mov.l	.L26,r12
	mov.l	r2,@(4,r7)
	add	r14,r1
	bt.s	.L27
	mov.l	r1,@(16,r7)
	mov	r3,r4
	mov	r9,r13
	mov	r5,r6
.L28:
	mov	r14,r0
	mov.l	@(4,r7),r2
	mov	r7,r3
	mov.l	@(r0,r4),r1
	add	#4,r1
	cmp/hi	r2,r1
	bt.s	.L29
	add	#16,r3
	mov	r7,r3
.L29:
	mov.l	@r3,r1
	dt	r6
	mov.l	@r1+,r2
	mov.l	r1,@r3
	mov.l	r2,@r13
	bf.s	.L28
	add	#4,r13
.L27:
	mov	r5,r6
	mov.l	r10,@(24,r14)
	shll2	r6
	mov.l	r11,@(4,r8)
	mov	#12,r1
	mov.l	r6,@(20,r14)
	mov	r14,r4
	mov.l	r8,@(8,r14)
	add	r1,r6
	mov.l	r1,@(12,r14)
	mov	#2,r5
	jsr	@r12
	mov.l	r9,@(16,r14)
.L23:
	add	#108,r14
	add	#112,r14
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	mov.l	@r15+,r13
	mov.l	@r15+,r12
	mov.l	@r15+,r11
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	rts
	mov.l	@r15+,r8
.L19:
	.word	0x00b8
.L20:
	.word	0x00d8
.L24:
	mov.b	r10,@(r0,r0)
.L25:
	mov.b	@(r0,r15),r0
	.align 2
.L22:
	.long	__get_errno_ptr
.L26:
	.long	slogsend
.Lfeslogi:
	.size	 slogi,.Lfeslogi-slogi
	.align 5
	.global	vslogf
	.type	 vslogf,@function
vslogf:
	mov.l	r8,@-r15
	mov.l	r9,@-r15
	mov.l	r10,@-r15
	mov.l	r11,@-r15
	mov.l	r12,@-r15
	mov.l	r13,@-r15
	mov.l	r14,@-r15
	mov	r5,r13
	mov.l	.L30,r8
	sts.l	pr,@-r15
	add	#-44,r15
	mov	r8,r11
	mov	r15,r14
	mov.l	r4,@(36,r14)
	jsr	@r8
	mov.l	r6,@(40,r14)
	mov.w	.L31,r1
	cmp/hi	r1,r0
	bt.s	.L32
	mov	#64,r0
	mov	r14,r7
	add	r14,r0
	mov	#0,r5
	mov.l	@(12,r0),r1
	add	#16,r7
	mov.l	@(16,r0),r2
	add	#-20,r15
	mov.l	r1,@(16,r14)
	mov.l	r2,@(20,r14)
	mov.l	@(24,r0),r4
	mov.l	@(20,r0),r3
	mov.l	r4,@(12,r7)
	mov.l	r3,@(8,r7)
	mov.l	@(28,r0),r6
	mov.l	r6,@(16,r7)
	mov.l	@(16,r14),r1
	mov.l	@(20,r14),r2
	mov.l	r1,@r15
	mov.l	.L33,r1
	mov.l	r4,@(12,r15)
	mov.l	r2,@(4,r15)
	mov	#0,r4
	mov.l	r3,@(8,r15)
	mov.l	r6,@(16,r15)
	jsr	@r1
	mov.l	@(40,r14),r6
	mov	r0,r10
	cmp/eq	#-1,r0
	bt.s	.L34
	add	#20,r15
	mov.w	.L35,r0
	add	#1,r10
	cmp/hi	r0,r10
	bf	.L36
	mov	r0,r10
.L36:
	mov	r10,r0
	bra	.L37
	add	#12,r0
.L32:
	mov.w	.L38,r0
	mov	r0,r10
	add	#-12,r10
.L37:
	jsr	@r11
	mov	r0,r9
	add	#3,r9
	mov	#-4,r8
	and	r9,r8
	cmp/hs	r0,r8
	bt.s	.L39
	mov	#0,r12
	shlr2	r9
	shll2	r9
	sub	r9,r15
	mov	r15,r12
.L39:
	tst	r12,r12
	bf.s	.L40
	mov	#64,r3
	mov.l	.L41,r1
	jsr	@r1
	nop
	mov	#12,r1
	mov.l	r1,@r0
	bra	.L34
	mov	#-1,r0
.L40:
	add	#-20,r15
	mov	r12,r11
	add	r14,r3
	mov	r10,r5
	mov.l	@(12,r3),r1
	add	#12,r11
	mov.l	@(16,r3),r2
	mov	r11,r4
	mov.l	r1,@r15
	mov.l	r2,@(4,r15)
	mov.l	@(24,r3),r2
	mov.l	@(20,r3),r1
	mov.l	r2,@(12,r15)
	mov.l	r1,@(8,r15)
	mov.l	@(28,r3),r1
	mov.l	r1,@(16,r15)
	mov.l	.L33,r1
	jsr	@r1
	mov.l	@(40,r14),r6
	cmp/eq	#-1,r0
	bt.s	.L34
	add	#20,r15
	add	#1,r0
	mov	r10,r9
	cmp/gt	r0,r9
	bf	.L42
	mov	r0,r9
.L42:
	mov	r13,r0
	and	#8,r0
	tst	r0,r0
	bt.s	.L43
	mov	#8,r0
	mov	r9,r8
	mov	#10,r1
	add	r11,r8
	mov	#2,r4
	mov.b	r1,@-r8
	mov	r11,r5
	mov.l	.L44,r1
	jsr	@r1
	mov	r9,r6
	mov	#0,r1
	mov.b	r1,@r8
	mov	#8,r0
.L43:
	mov	r9,r6
	or	r0,r13
	mov	r14,r4
	mov.l	r13,@r12
	add	#12,r6
	mov.l	@(36,r14),r1
	mov	#1,r5
	mov.l	r1,@(4,r12)
	mov.l	.L45,r1
	mov.l	r12,@(8,r14)
	jsr	@r1
	mov.l	r6,@(12,r14)
.L34:
	add	#44,r14
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	mov.l	@r15+,r13
	mov.l	@r15+,r12
	mov.l	@r15+,r11
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	rts
	mov.l	@r15+,r8
.L31:
	bsrf	r8
.L35:
	.word	0x03f8
.L38:
	mov.b	r0,@(r0,r4)
	.align 2
.L30:
	.long	__stackavail
.L33:
	.long	vsnprintf
.L41:
	.long	__get_errno_ptr
.L44:
	.long	write
.L45:
	.long	slogsend
.Lfevslogf:
	.size	 vslogf,.Lfevslogf-vslogf
	.align 5
	.global	slogf
	.type	 slogf,@function
slogf:
	mov.l	r14,@-r15
	sts.l	pr,@-r15
	add	#-56,r15
	mov	r15,r14
	mov	r14,r1
	mov.l	r7,@(52,r14)
	add	#44,r1
	add	#4,r1
	fmov	fr10,@r1
	add	#-20,r15
	fmov	fr11,@-r1
	fmov	fr8,@-r1
	fmov	fr9,@-r1
	fmov	fr6,@-r1
	fmov	fr7,@-r1
	fmov	fr4,@-r1
	fmov	fr5,@-r1
	mov.l	r1,@(8,r14)
	mov	r14,r1
	add	#52,r1
	mov.l	r1,@(12,r14)
	mov.l	r1,@r14
	add	#4,r1
	mov.l	r1,@(4,r14)
	mov	#64,r1
	mov.l	@(4,r14),r2
	add	r14,r1
	mov.l	r1,@(16,r14)
	mov.l	@r14,r1
	mov.l	r2,@(4,r15)
	mov.l	r1,@r15
	mov.l	@(8,r14),r1
	mov.l	@(12,r14),r2
	mov.l	r1,@(8,r15)
	mov	#64,r1
	mov.l	r2,@(12,r15)
	add	r14,r1
	mov.l	r1,@(16,r15)
	mov.l	.L46,r1
	jsr	@r1
	add	#56,r14
	mov	r14,r15
	lds.l	@r15+,pr
	rts
	mov.l	@r15+,r14
	.align 2
.L46:
	.long	vslogf
.Lfeslogf:
	.size	 slogf,.Lfeslogf-slogf
	.local	__slog_mux
	.comm	__slog_mux,8,4

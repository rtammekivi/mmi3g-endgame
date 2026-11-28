	.little
gcc2_compiled.:
	.section	.ident
	.string	"$IQ: slog.c,v 1.17 $"
	.global	_slogfd
	.data
	.align 2
	.type	 _slogfd,@object
	.size	 _slogfd,4
_slogfd:
	.long	0x40000000
	.global	__slog_mux
	.align 2
	.type	 __slog_mux,@object
	.size	 __slog_mux,8
__slog_mux:
	.long	0x80000000
	.long	0xffffffff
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
	mov	r5,r11
	mov.l	r13,@-r15
	mov	r4,r12
	mov.l	r14,@-r15
	mov	#0,r13
	mov.l	.L804131c,r8
	sts.l	pr,@-r15
	add	#-16,r15
	mov	r8,r4
	mov	r15,r14
	mov	r14,r2
	add	#2,r2
	mov.w	r1,@r2
	mov	#0,r1
	mov.l	r6,@(4,r14)
	mov.l	r1,@(8,r14)
	mov.l	r1,@(12,r14)
	mov	#16,r1
	mov.l	r14,@r12
	mov.l	r1,@(4,r12)
	mov.l	.L8041320,r1
	jsr	@r1
	nop
	mov	r0,r9
	tst	r9,r9
	bt	.L804128e
	mov.l	.L8041324,r1
	jsr	@r1
	nop
	mov.l	r9,@r0
	mov	#-1,r0
	bra	.L8041302
	nop
.L804128e:
	mov.l	.L8041328,r10
	add	#1,r11
	bra	.L80412d0
	nop
.L8041296:
	mov.l	.L8041324,r1
	jsr	@r1
	nop
	mov	r0,r1
	mov.l	@r1,r0
	cmp/eq	#89,r0
	bt	.L80412a8
	cmp/eq	#9,r0
	bf	.L80412f8
.L80412a8:
	mov.l	@r10,r4
	cmp/eq	r9,r4
	bt	.L80412c0
	mov.l	.L804132c,r1
	jsr	@r1
	nop
	mov.l	r9,@r10
	tst	r13,r13
	bf	.L80412f8
	mov	#1,r13
	bra	.L80412d0
	nop
.L80412c0:
	mov.l	.L8041330,r1
	mov	#1,r5
	mov.l	.L8041334,r4
	jsr	@r1
	nop
	mov.l	r0,@r10
	cmp/eq	#-1,r0
	bt	.L80412f8
.L80412d0:
	mov.l	.L8041338,r9
	mov.l	@r10,r4
	mov.w	.L804131a,r1
	cmp/eq	r9,r4
	bf	.L80412dc
	mov	#2,r1
.L80412dc:
	mov.w	r1,@r14
	add	#-4,r15
	mov	#0,r1
	mov	r12,r5
	mov.l	r1,@r15
	mov	r11,r6
	mov.l	.L804133c,r1
	mov	#0,r7
	jsr	@r1
	nop
	mov	r0,r8
	add	#4,r15
	cmp/eq	#-1,r0
	bt	.L8041296
.L80412f8:
	mov.l	.L8041340,r1
	mov.l	.L804131c,r4
	jsr	@r1
	nop
	mov	r8,r0
.L8041302:
	add	#16,r14
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	mov.l	@r15+,r13
	mov.l	@r15+,r12
	mov.l	@r15+,r11
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	mov.l	@r15+,r8
	rts
	nop
.L804131a:
	stc	sr,r1
.L804131c:
	.long	__slog_mux
.L8041320:
	.long	pthread_mutex_lock
.L8041324:
	.long	__get_errno_ptr
.L8041328:
	.long	_slogfd
.L804132c:
	.long	close
.L8041330:
	.long	open
.L8041334:
	.long	.LC0
.L8041338:
	.long	0x40000000
.L804133c:
	.long	MsgSendv
.L8041340:
	.long	pthread_mutex_unlock
.Lfe_slogsend:
	.size	 slogsend,.Lfe_slogsend-slogsend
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
	mov.l	.L8041394,r1
	mov	r7,r6
	add	#36,r14
	jsr	@r1
	nop
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	rts
	.align 2
.L8041394:
	.long	slogsend
.Lfe_slogb:
	.size	 slogb,.Lfe_slogb-slogb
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
	mov	r4,r11
	mov.l	r14,@-r15
	mov.w	.L804147c,r2
	sts.l	pr,@-r15
	add	#-112,r15
	mov.w	.L804147e,r0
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
	bf	.L80413f2
	mov.l	.L8041484,r1
	jsr	@r1
	nop
	mov	#22,r1
	mov.l	r1,@r0
	mov	#-1,r0
	bra	.L8041462
	nop
.L80413f2:
	mov.w	.L8041480,r3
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
	mov.w	.L8041482,r1
	add	#24,r8
	mov.l	.L8041488,r12
	mov.l	r2,@(4,r7)
	add	r14,r1
	mov.l	r1,@(16,r7)
	bt	.L8041446
	mov	r3,r4
	mov	r9,r13
	mov	r5,r6
.L8041426:
	mov	r14,r0
	mov.l	@(4,r7),r2
	mov	r7,r3
	mov.l	@(r0,r4),r1
	add	#16,r3
	add	#4,r1
	cmp/hi	r2,r1
	bt	.L8041438
	mov	r7,r3
.L8041438:
	mov.l	@r3,r1
	dt	r6
	mov.l	@r1+,r2
	mov.l	r1,@r3
	mov.l	r2,@r13
	add	#4,r13
	bf	.L8041426
.L8041446:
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
	mov.l	r9,@(16,r14)
	jsr	@r12
	nop
.L8041462:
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
	mov.l	@r15+,r8
	rts
	nop
.L804147c:
	.word	0x00b8
.L804147e:
	.word	0x00d8
.L8041480:
	mov.b	r10,@(r0,r0)
.L8041482:
	mov.b	@(r0,r15),r0
.L8041484:
	.long	__get_errno_ptr
.L8041488:
	.long	slogsend
.Lfe_slogi:
	.size	 slogi,.Lfe_slogi-slogi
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
	mov.l	.L80415e8,r8
	sts.l	pr,@-r15
	add	#-44,r15
	mov	r8,r11
	mov	r15,r14
	mov.l	r4,@(36,r14)
	mov.l	r6,@(40,r14)
	jsr	@r8
	nop
	mov.w	.L80415e0,r1
	cmp/hi	r1,r0
	bt	.L804151a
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
	mov.l	.L80415ec,r1
	mov.l	r4,@(12,r15)
	mov.l	r2,@(4,r15)
	mov	#0,r4
	mov.l	r3,@(8,r15)
	mov.l	r6,@(16,r15)
	mov.l	@(40,r14),r6
	jsr	@r1
	nop
	mov	r0,r10
	add	#20,r15
	cmp/eq	#-1,r0
	bt	.L80415c8
	mov.w	.L80415e2,r0
	add	#1,r10
	cmp/hi	r0,r10
	bf	.L8041512
	mov	r0,r10
.L8041512:
	mov	r10,r0
	add	#12,r0
	bra	.L8041520
	nop
.L804151a:
	mov.w	.L80415e4,r0
	mov	r0,r10
	add	#-12,r10
.L8041520:
	mov	r0,r9
	jsr	@r11
	nop
	add	#3,r9
	mov	#-4,r8
	and	r9,r8
	cmp/hs	r0,r8
	bt	.L804153c
	shlr2	r9
	shll2	r9
	sub	r9,r15
	mov	r15,r12
	bra	.L804153e
	nop
.L804153c:
	mov	#0,r12
.L804153e:
	tst	r12,r12
	bf	.L8041552
	mov.l	.L80415f0,r1
	jsr	@r1
	nop
	mov	#12,r1
	mov.l	r1,@r0
	mov	#-1,r0
	bra	.L80415c8
	nop
.L8041552:
	mov	#64,r3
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
	mov.l	.L80415ec,r1
	mov.l	@(40,r14),r6
	jsr	@r1
	nop
	add	#20,r15
	cmp/eq	#-1,r0
	bt	.L80415c8
	add	#1,r0
	mov	r10,r9
	cmp/gt	r0,r9
	bf	.L804158c
	mov	r0,r9
.L804158c:
	mov	r13,r0
	and	#8,r0
	tst	r0,r0
	bt	.L80415ac
	mov	r9,r8
	mov	#10,r1
	add	r11,r8
	mov	#2,r4
	mov.b	r1,@-r8
	mov	r11,r5
	mov.l	.L80415f4,r1
	mov	r9,r6
	jsr	@r1
	nop
	mov	#0,r1
	mov.b	r1,@r8
.L80415ac:
	mov	#8,r0
	mov	r9,r6
	or	r0,r13
	mov	r14,r4
	mov.l	r13,@r12
	add	#12,r6
	mov.l	@(36,r14),r1
	mov	#1,r5
	mov.l	r1,@(4,r12)
	mov.l	.L80415f8,r1
	mov.l	r12,@(8,r14)
	mov.l	r6,@(12,r14)
	jsr	@r1
	nop
.L80415c8:
	add	#44,r14
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	mov.l	@r15+,r13
	mov.l	@r15+,r12
	mov.l	@r15+,r11
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	mov.l	@r15+,r8
	rts
	nop
.L80415e0:
	bsrf	r8
.L80415e2:
	.word	0x03f8
.L80415e4:
	mov.b	r0,@(r0,r4)
	.align 2
.L80415e8:
	.long	__stackavail
.L80415ec:
	.long	vsnprintf
.L80415f0:
	.long	__get_errno_ptr
.L80415f4:
	.long	write
.L80415f8:
	.long	slogsend
.Lfe_vslogf:
	.size	 vslogf,.Lfe_vslogf-vslogf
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
	add	#56,r14
	mov.l	.L8041660,r1
	jsr	@r1
	nop
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	rts
	nop
	.align 2
.L8041660:
	.long	vslogf
.Lfe_slogf:
	.size	 slogf,.Lfe_slogf-slogf
	.ident	"GCC: (GNU) 2.95.3"

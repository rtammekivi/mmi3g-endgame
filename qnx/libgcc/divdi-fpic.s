	.text
	.align 5
	.global	__divdi3_i4
	.type	__divdi3_i4,@function
__divdi3_i4:
	.short 0x2f86	! mov.l r8,@-r15
	.short 0x4511	! cmp/pz r5
	.short 0x2f96	! mov.l r9,@-r15
	.short 0x2fa6	! mov.l r10,@-r15
	.short 0x2fc6	! mov.l r12,@-r15
	.short 0xea00	! mov #0,r10
	.short 0xc714	! mova 60 <__divdi3_i4+0x60>,r0
	.short 0xdc14	! mov.l 60 <__divdi3_i4+0x60>,r12 ! 0 <__divdi3_i4>
	.short 0x2fe6	! mov.l r14,@-r15
	.short 0x4f22	! sts.l pr,@-r15
	.short 0x3c0c	! add r0,r12
	.short 0x6ef3	! mov r15,r14
	.short 0x8905	! bt 26 <__divdi3_i4+0x26>
	.short 0x0008	! clrt
	.short 0xeaff	! mov #-1,r10
	.short 0x614a	! negc r4,r1
	.short 0x625a	! negc r5,r2
	.short 0x6413	! mov r1,r4
	.short 0x6523	! mov r2,r5
	.short 0x4711	! cmp/pz r7
	.short 0x8905	! bt 36 <__divdi3_i4+0x36>
	.short 0x0008	! clrt
	.short 0x6aa7	! not r10,r10
	.short 0x686a	! negc r6,r8
	.short 0x697a	! negc r7,r9
	.short 0x6683	! mov r8,r6
	.short 0x6793	! mov r9,r7
	.short 0x7ffc	! add #-4,r15
	.short 0xe100	! mov #0,r1
	.short 0x2f12	! mov.l r1,@r15
	.short 0xd109	! mov.l 64 <__divdi3_i4+0x64>,r1 ! 22
	.short 0x0103	! bsrf r1
.Lp64:
	.short 0x0009	! nop
	.short 0x2aa8	! tst r10,r10
	.short 0x8902	! bt 4c <__divdi3_i4+0x4c>
	.short 0x0008	! clrt
	.short 0x600a	! negc r0,r0
	.short 0x611a	! negc r1,r1
	.short 0x6fe3	! mov r14,r15
	.short 0x4f26	! lds.l @r15+,pr
	.short 0x6ef6	! mov.l @r15+,r14
	.short 0x6cf6	! mov.l @r15+,r12
	.short 0x6af6	! mov.l @r15+,r10
	.short 0x69f6	! mov.l @r15+,r9
	.short 0x68f6	! mov.l @r15+,r8
	.short 0x000b	! rts
	.short 0x0009	! nop
	.short 0x0009	! nop
	.long	_GLOBAL_OFFSET_TABLE_
	.long	__udivmoddi4@PLT+.-2-.Lp64
	.size	__divdi3_i4,.-__divdi3_i4
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.global	__udivdi3_i4
	.type	__udivdi3_i4,@function
__udivdi3_i4:
	.short 0x2fc6	! mov.l r12,@-r15
	.short 0xe100	! mov #0,r1
	.short 0x2fe6	! mov.l r14,@-r15
	.short 0x4f22	! sts.l pr,@-r15
	.short 0x6ef3	! mov r15,r14
	.short 0xc708	! mova ac <__udivdi3_i4+0x2c>,r0
	.short 0x7ffc	! add #-4,r15
	.short 0xdc07	! mov.l ac <__udivdi3_i4+0x2c>,r12 ! 0 <__divdi3_i4>
	.short 0x2f12	! mov.l r1,@r15
	.short 0xd107	! mov.l b0 <__udivdi3_i4+0x30>,r1 ! 16
	.short 0x3c0c	! add r0,r12
	.short 0x0103	! bsrf r1
.Lpb0:
	.short 0x0009	! nop
	.short 0x6213	! mov r1,r2
	.short 0x6103	! mov r0,r1
	.short 0x6123	! mov r2,r1
	.short 0x6fe3	! mov r14,r15
	.short 0x4f26	! lds.l @r15+,pr
	.short 0x6ef6	! mov.l @r15+,r14
	.short 0x6cf6	! mov.l @r15+,r12
	.short 0x000b	! rts
	.short 0x0009	! nop
	.long	_GLOBAL_OFFSET_TABLE_
	.long	__udivmoddi4@PLT+.-2-.Lpb0
	.size	__udivdi3_i4,.-__udivdi3_i4

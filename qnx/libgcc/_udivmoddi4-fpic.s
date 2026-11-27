	.text
	.align 5
	.global	__udivmoddi4
	.type	__udivmoddi4,@function
__udivmoddi4:
	.short 0x2f86	! mov.l r8,@-r15
	.short 0x2f96	! mov.l r9,@-r15
	.short 0x2fa6	! mov.l r10,@-r15
	.short 0x6963	! mov r6,r9
	.short 0x2fb6	! mov.l r11,@-r15
	.short 0x6a53	! mov r5,r10
	.short 0x2fc6	! mov.l r12,@-r15
	.short 0x6b73	! mov r7,r11
	.short 0x2fd6	! mov.l r13,@-r15
	.short 0x2bb8	! tst r11,r11
	.short 0x2fe6	! mov.l r14,@-r15
	.short 0xc758	! mova 178 <__udivmoddi4+0x178>,r0
	.short 0x4f22	! sts.l pr,@-r15
	.short 0xdc57	! mov.l 178 <__udivmoddi4+0x178>,r12 ! 0 <__udivmoddi4>
	.short 0x7fdc	! add #-36,r15
	.short 0x6ef3	! mov r15,r14
	.short 0x1e44	! mov.l r4,@(16,r14)
	.short 0x3c0c	! add r0,r12
	.short 0x8901	! bt 2a <__udivmoddi4+0x2a>
	.short 0xa17b	! bra 320 <__udivmoddi4+0x320>
	.short 0x0009	! nop
	.short 0x39a6	! cmp/hi r10,r9
	.short 0x8901	! bt 32 <__udivmoddi4+0x32>
	.short 0xa077	! bra 120 <__udivmoddi4+0x120>
	.short 0x0009	! nop
	.short 0xd152	! mov.l 17c <__udivmoddi4+0x17c>,r1 ! ffff
	.short 0x6363	! mov r6,r3
	.short 0x3916	! cmp/hi r1,r9
	.short 0x8906	! bt 48 <__udivmoddi4+0x48>
	.short 0x919c	! mov.w 176 <__udivmoddi4+0x176>,r1 ! ff
	.short 0x3916	! cmp/hi r1,r9
	.short 0x0229	! movt r2
	.short 0x4208	! shll2 r2
	.short 0x322c	! add r2,r2
	.short 0xa005	! bra 52 <__udivmoddi4+0x52>
	.short 0x0009	! nop
	.short 0xd14d	! mov.l 180 <__udivmoddi4+0x180>,r1 ! ffffff
	.short 0xe218	! mov #24,r2
	.short 0x3916	! cmp/hi r1,r9
	.short 0x8900	! bt 52 <__udivmoddi4+0x52>
	.short 0xe210	! mov #16,r2
	.short 0xd04c	! mov.l 184 <__udivmoddi4+0x184>,r0 ! 0 <__udivmoddi4>
	.short 0x612b	! neg r2,r1
	.short 0x431d	! shld r1,r3
	.short 0x00ce	! mov.l @(r0,r12),r0
	.short 0x013c	! mov.b @(r0,r3),r1
	.short 0x611c	! extu.b r1,r1
	.short 0x312c	! add r2,r1
	.short 0x611b	! neg r1,r1
	.short 0x7120	! add #32,r1
	.short 0x1e16	! mov.l r1,@(24,r14)
	.short 0x2118	! tst r1,r1
	.short 0x890c	! bt 84 <__udivmoddi4+0x84>
	.short 0x4a1d	! shld r1,r10
	.short 0x491d	! shld r1,r9
	.short 0x71e0	! add #-32,r1
	.short 0x1e16	! mov.l r1,@(24,r14)
	.short 0x51e4	! mov.l @(16,r14),r1
	.short 0x50e6	! mov.l @(24,r14),r0
	.short 0x410d	! shld r0,r1
	.short 0x2a1b	! or r1,r10
	.short 0x51e4	! mov.l @(16,r14),r1
	.short 0x7020	! add #32,r0
	.short 0x1e06	! mov.l r0,@(24,r14)
	.short 0x410d	! shld r0,r1
	.short 0x1e14	! mov.l r1,@(16,r14)
	.short 0x6893	! mov r9,r8
	.short 0xc740	! mova 188 <__udivmoddi4+0x188>,r0
	.short 0xd33f	! mov.l 188 <__udivmoddi4+0x188>,r3 ! 0 <__udivmoddi4>
	.short 0x64a3	! mov r10,r4
	.short 0x4829	! shlr16 r8
	.short 0x330c	! add r0,r3
	.short 0x6583	! mov r8,r5
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x075a	! sts fpul,r7
	.short 0x64a3	! mov r10,r4
	.short 0x6583	! mov r8,r5
	.short 0x6b9d	! extu.w r9,r11
	.short 0x0787	! mul.l r8,r7
	.short 0x67a3	! mov r10,r7
	.short 0x011a	! sts macl,r1
	.short 0x3718	! sub r1,r7
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x0a5a	! sts fpul,r10
	.short 0x50e4	! mov.l @(16,r14),r0
	.short 0x0ab7	! mul.l r11,r10
	.short 0x207d	! xtrct r7,r0
	.short 0x6703	! mov r0,r7
	.short 0x021a	! sts macl,r2
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8907	! bt ca <__udivmoddi4+0xca>
	.short 0x379c	! add r9,r7
	.short 0x7aff	! add #-1,r10
	.short 0x3792	! cmp/hs r9,r7
	.short 0x8b03	! bf ca <__udivmoddi4+0xca>
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8901	! bt ca <__udivmoddi4+0xca>
	.short 0x7aff	! add #-1,r10
	.short 0x379c	! add r9,r7
	.short 0xc72f	! mova 188 <__udivmoddi4+0x188>,r0
	.short 0xd32e	! mov.l 188 <__udivmoddi4+0x188>,r3 ! 0 <__udivmoddi4>
	.short 0x6583	! mov r8,r5
	.short 0x3728	! sub r2,r7
	.short 0x330c	! add r0,r3
	.short 0x6473	! mov r7,r4
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x065a	! sts fpul,r6
	.short 0x6473	! mov r7,r4
	.short 0x6583	! mov r8,r5
	.short 0x0687	! mul.l r8,r6
	.short 0x6673	! mov r7,r6
	.short 0x011a	! sts macl,r1
	.short 0x3618	! sub r1,r6
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x035a	! sts fpul,r3
	.short 0xe010	! mov #16,r0
	.short 0x4628	! shll16 r6
	.short 0x00ed	! mov.w @(r0,r14),r0
	.short 0x03b7	! mul.l r11,r3
	.short 0x610d	! extu.w r0,r1
	.short 0x261b	! or r1,r6
	.short 0x021a	! sts macl,r2
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8907	! bt 110 <__udivmoddi4+0x110>
	.short 0x369c	! add r9,r6
	.short 0x73ff	! add #-1,r3
	.short 0x3692	! cmp/hs r9,r6
	.short 0x8b03	! bf 110 <__udivmoddi4+0x110>
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8901	! bt 110 <__udivmoddi4+0x110>
	.short 0x73ff	! add #-1,r3
	.short 0x369c	! add r9,r6
	.short 0x60a3	! mov r10,r0
	.short 0x3628	! sub r2,r6
	.short 0x4028	! shll16 r0
	.short 0x1e64	! mov.l r6,@(16,r14)
	.short 0x203b	! or r3,r0
	.short 0xed00	! mov #0,r13
	.short 0xa0e2	! bra 2e4 <__udivmoddi4+0x2e4>
	.short 0x0009	! nop
	.short 0x2998	! tst r9,r9
	.short 0x8b07	! bf 134 <__udivmoddi4+0x134>
	.short 0xc718	! mova 188 <__udivmoddi4+0x188>,r0
	.short 0xd318	! mov.l 188 <__udivmoddi4+0x188>,r3 ! 0 <__udivmoddi4>
	.short 0xe401	! mov #1,r4
	.short 0x330c	! add r0,r3
	.short 0xe500	! mov #0,r5
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x095a	! sts fpul,r9
	.short 0xd111	! mov.l 17c <__udivmoddi4+0x17c>,r1 ! ffff
	.short 0x3916	! cmp/hi r1,r9
	.short 0x8906	! bt 148 <__udivmoddi4+0x148>
	.short 0x911c	! mov.w 176 <__udivmoddi4+0x176>,r1 ! ff
	.short 0x3916	! cmp/hi r1,r9
	.short 0x0229	! movt r2
	.short 0x4208	! shll2 r2
	.short 0x322c	! add r2,r2
	.short 0xa005	! bra 152 <__udivmoddi4+0x152>
	.short 0x0009	! nop
	.short 0xd10d	! mov.l 180 <__udivmoddi4+0x180>,r1 ! ffffff
	.short 0xe218	! mov #24,r2
	.short 0x3916	! cmp/hi r1,r9
	.short 0x8900	! bt 152 <__udivmoddi4+0x152>
	.short 0xe210	! mov #16,r2
	.short 0xd30c	! mov.l 184 <__udivmoddi4+0x184>,r3 ! 0 <__udivmoddi4>
	.short 0x612b	! neg r2,r1
	.short 0x6033	! mov r3,r0
	.short 0x03ce	! mov.l @(r0,r12),r3
	.short 0x6093	! mov r9,r0
	.short 0x401d	! shld r1,r0
	.short 0x013c	! mov.b @(r0,r3),r1
	.short 0x611c	! extu.b r1,r1
	.short 0x312c	! add r2,r1
	.short 0x611b	! neg r1,r1
	.short 0x7120	! add #32,r1
	.short 0x1e16	! mov.l r1,@(24,r14)
	.short 0x2118	! tst r1,r1
	.short 0x8b18	! bf 1a0 <__udivmoddi4+0x1a0>
	.short 0x3a98	! sub r9,r10
	.short 0xed01	! mov #1,r13
	.short 0xa06c	! bra 24e <__udivmoddi4+0x24e>
	.short 0x0009	! nop
	.short 0x00ff	! mac.l @r15+,@r0+
	.long	_GLOBAL_OFFSET_TABLE_
	.short 0xffff	! .word 0xffff
	.short 0x0000	! .word 0x0000
	.short 0xffff	! .word 0xffff
	.short 0x00ff	! mac.l @r15+,@r0+
	.long	__clz_tab@GOT
	.long	__udivsi3_i4@PLT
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
	.short 0x51e6	! mov.l @(24,r14),r1
	.short 0x66a3	! mov r10,r6
	.short 0x53e6	! mov.l @(24,r14),r3
	.short 0x491d	! shld r1,r9
	.short 0x6213	! mov r1,r2
	.short 0x4a1d	! shld r1,r10
	.short 0x51e4	! mov.l @(16,r14),r1
	.short 0x72e0	! add #-32,r2
	.short 0x462d	! shld r2,r6
	.short 0x412d	! shld r2,r1
	.short 0x52e4	! mov.l @(16,r14),r2
	.short 0x2a1b	! or r1,r10
	.short 0x423d	! shld r3,r2
	.short 0x1e24	! mov.l r2,@(16,r14)
	.short 0x6893	! mov r9,r8
	.short 0xc77f	! mova 3bc <__udivmoddi4+0x3bc>,r0
	.short 0xd37e	! mov.l 3bc <__udivmoddi4+0x3bc>,r3 ! 0 <__udivmoddi4>
	.short 0x6463	! mov r6,r4
	.short 0x4829	! shlr16 r8
	.short 0x330c	! add r0,r3
	.short 0x6583	! mov r8,r5
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x075a	! sts fpul,r7
	.short 0x6463	! mov r6,r4
	.short 0x6583	! mov r8,r5
	.short 0x6d9d	! extu.w r9,r13
	.short 0x0787	! mul.l r8,r7
	.short 0x6763	! mov r6,r7
	.short 0x011a	! sts macl,r1
	.short 0x3718	! sub r1,r7
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x0b5a	! sts fpul,r11
	.short 0x60a3	! mov r10,r0
	.short 0x0bd7	! mul.l r13,r11
	.short 0x207d	! xtrct r7,r0
	.short 0x6703	! mov r0,r7
	.short 0x021a	! sts macl,r2
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8907	! bt 202 <__udivmoddi4+0x202>
	.short 0x379c	! add r9,r7
	.short 0x7bff	! add #-1,r11
	.short 0x3792	! cmp/hs r9,r7
	.short 0x8b03	! bf 202 <__udivmoddi4+0x202>
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8901	! bt 202 <__udivmoddi4+0x202>
	.short 0x7bff	! add #-1,r11
	.short 0x379c	! add r9,r7
	.short 0xc76e	! mova 3bc <__udivmoddi4+0x3bc>,r0
	.short 0xd36d	! mov.l 3bc <__udivmoddi4+0x3bc>,r3 ! 0 <__udivmoddi4>
	.short 0x6583	! mov r8,r5
	.short 0x3728	! sub r2,r7
	.short 0x330c	! add r0,r3
	.short 0x6473	! mov r7,r4
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x065a	! sts fpul,r6
	.short 0x6473	! mov r7,r4
	.short 0x6583	! mov r8,r5
	.short 0x0687	! mul.l r8,r6
	.short 0x6673	! mov r7,r6
	.short 0x011a	! sts macl,r1
	.short 0x3618	! sub r1,r6
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x035a	! sts fpul,r3
	.short 0x4628	! shll16 r6
	.short 0x03d7	! mul.l r13,r3
	.short 0x61ad	! extu.w r10,r1
	.short 0x261b	! or r1,r6
	.short 0x021a	! sts macl,r2
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8907	! bt 244 <__udivmoddi4+0x244>
	.short 0x369c	! add r9,r6
	.short 0x73ff	! add #-1,r3
	.short 0x3692	! cmp/hs r9,r6
	.short 0x8b03	! bf 244 <__udivmoddi4+0x244>
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8901	! bt 244 <__udivmoddi4+0x244>
	.short 0x73ff	! add #-1,r3
	.short 0x369c	! add r9,r6
	.short 0x6db3	! mov r11,r13
	.short 0x6a63	! mov r6,r10
	.short 0x4d28	! shll16 r13
	.short 0x3a28	! sub r2,r10
	.short 0x2d3b	! or r3,r13
	.short 0x6893	! mov r9,r8
	.short 0xc75a	! mova 3bc <__udivmoddi4+0x3bc>,r0
	.short 0xd35a	! mov.l 3bc <__udivmoddi4+0x3bc>,r3 ! 0 <__udivmoddi4>
	.short 0x64a3	! mov r10,r4
	.short 0x4829	! shlr16 r8
	.short 0x330c	! add r0,r3
	.short 0x6583	! mov r8,r5
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x075a	! sts fpul,r7
	.short 0x64a3	! mov r10,r4
	.short 0x6583	! mov r8,r5
	.short 0x6b9d	! extu.w r9,r11
	.short 0x0787	! mul.l r8,r7
	.short 0x67a3	! mov r10,r7
	.short 0x011a	! sts macl,r1
	.short 0x3718	! sub r1,r7
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x0a5a	! sts fpul,r10
	.short 0x50e4	! mov.l @(16,r14),r0
	.short 0x0ab7	! mul.l r11,r10
	.short 0x207d	! xtrct r7,r0
	.short 0x6703	! mov r0,r7
	.short 0x021a	! sts macl,r2
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8907	! bt 294 <__udivmoddi4+0x294>
	.short 0x379c	! add r9,r7
	.short 0x7aff	! add #-1,r10
	.short 0x3792	! cmp/hs r9,r7
	.short 0x8b03	! bf 294 <__udivmoddi4+0x294>
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8901	! bt 294 <__udivmoddi4+0x294>
	.short 0x7aff	! add #-1,r10
	.short 0x379c	! add r9,r7
	.short 0xc749	! mova 3bc <__udivmoddi4+0x3bc>,r0
	.short 0xd349	! mov.l 3bc <__udivmoddi4+0x3bc>,r3 ! 0 <__udivmoddi4>
	.short 0x6583	! mov r8,r5
	.short 0x3728	! sub r2,r7
	.short 0x330c	! add r0,r3
	.short 0x6473	! mov r7,r4
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x065a	! sts fpul,r6
	.short 0x6473	! mov r7,r4
	.short 0x6583	! mov r8,r5
	.short 0x0687	! mul.l r8,r6
	.short 0x6673	! mov r7,r6
	.short 0x011a	! sts macl,r1
	.short 0x3618	! sub r1,r6
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x035a	! sts fpul,r3
	.short 0xe010	! mov #16,r0
	.short 0x4628	! shll16 r6
	.short 0x00ed	! mov.w @(r0,r14),r0
	.short 0x03b7	! mul.l r11,r3
	.short 0x610d	! extu.w r0,r1
	.short 0x261b	! or r1,r6
	.short 0x021a	! sts macl,r2
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8907	! bt 2da <__udivmoddi4+0x2da>
	.short 0x369c	! add r9,r6
	.short 0x73ff	! add #-1,r3
	.short 0x3692	! cmp/hs r9,r6
	.short 0x8b03	! bf 2da <__udivmoddi4+0x2da>
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8901	! bt 2da <__udivmoddi4+0x2da>
	.short 0x73ff	! add #-1,r3
	.short 0x369c	! add r9,r6
	.short 0x60a3	! mov r10,r0
	.short 0x3628	! sub r2,r6
	.short 0x4028	! shll16 r0
	.short 0x1e64	! mov.l r6,@(16,r14)
	.short 0x203b	! or r3,r0
	.short 0xe140	! mov #64,r1
	.short 0x31ec	! add r14,r1
	.short 0x5111	! mov.l @(4,r1),r1
	.short 0x2118	! tst r1,r1
	.short 0x895c	! bt 3a8 <__udivmoddi4+0x3a8>
	.short 0x52e6	! mov.l @(24,r14),r2
	.short 0xe500	! mov #0,r5
	.short 0x53e4	! mov.l @(16,r14),r3
	.short 0x612b	! neg r2,r1
	.short 0x431d	! shld r1,r3
	.short 0x1e32	! mov.l r3,@(8,r14)
	.short 0xe344	! mov #68,r3
	.short 0x1e53	! mov.l r5,@(12,r14)
	.short 0x33ec	! add r14,r3
	.short 0xa11b	! bra 53a <__udivmoddi4+0x53a>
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
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0x3ba6	! cmp/hi r10,r11
	.short 0x8b0d	! bf 340 <__udivmoddi4+0x340>
	.short 0xe740	! mov #64,r7
	.short 0xe000	! mov #0,r0
	.short 0x37ec	! add r14,r7
	.short 0xed00	! mov #0,r13
	.short 0x5771	! mov.l @(4,r7),r7
	.short 0x2778	! tst r7,r7
	.short 0x893a	! bt 3a8 <__udivmoddi4+0x3a8>
	.short 0x1e42	! mov.l r4,@(8,r14)
	.short 0xe344	! mov #68,r3
	.short 0x1ea3	! mov.l r10,@(12,r14)
	.short 0x33ec	! add r14,r3
	.short 0xa0fe	! bra 53a <__udivmoddi4+0x53a>
	.short 0x0009	! nop
	.short 0x0009	! nop
	.short 0xd11f	! mov.l 3c0 <__udivmoddi4+0x3c0>,r1 ! ffff
	.short 0x3b16	! cmp/hi r1,r11
	.short 0x8906	! bt 354 <__udivmoddi4+0x354>
	.short 0x9137	! mov.w 3b8 <__udivmoddi4+0x3b8>,r1 ! ff
	.short 0x3b16	! cmp/hi r1,r11
	.short 0x0229	! movt r2
	.short 0x4208	! shll2 r2
	.short 0x322c	! add r2,r2
	.short 0xa005	! bra 35e <__udivmoddi4+0x35e>
	.short 0x0009	! nop
	.short 0xd11b	! mov.l 3c4 <__udivmoddi4+0x3c4>,r1 ! ffffff
	.short 0xe218	! mov #24,r2
	.short 0x3b16	! cmp/hi r1,r11
	.short 0x8900	! bt 35e <__udivmoddi4+0x35e>
	.short 0xe210	! mov #16,r2
	.short 0xd31a	! mov.l 3c8 <__udivmoddi4+0x3c8>,r3 ! 0 <__udivmoddi4>
	.short 0x612b	! neg r2,r1
	.short 0x6033	! mov r3,r0
	.short 0x03ce	! mov.l @(r0,r12),r3
	.short 0x60b3	! mov r11,r0
	.short 0x401d	! shld r1,r0
	.short 0x013c	! mov.b @(r0,r3),r1
	.short 0x611c	! extu.b r1,r1
	.short 0x312c	! add r2,r1
	.short 0x611b	! neg r1,r1
	.short 0x7120	! add #32,r1
	.short 0x1e16	! mov.l r1,@(24,r14)
	.short 0x2118	! tst r1,r1
	.short 0x8b32	! bf 3e0 <__udivmoddi4+0x3e0>
	.short 0x3ab6	! cmp/hi r11,r10
	.short 0x8902	! bt 384 <__udivmoddi4+0x384>
	.short 0x51e4	! mov.l @(16,r14),r1
	.short 0x3192	! cmp/hs r9,r1
	.short 0x8b0a	! bf 39a <__udivmoddi4+0x39a>
	.short 0xe001	! mov #1,r0
	.short 0x52e4	! mov.l @(16,r14),r2
	.short 0x53e4	! mov.l @(16,r14),r3
	.short 0x3298	! sub r9,r2
	.short 0x3ab8	! sub r11,r10
	.short 0x3236	! cmp/hi r3,r2
	.short 0x1e24	! mov.l r2,@(16,r14)
	.short 0x0129	! movt r1
	.short 0x3a18	! sub r1,r10
	.short 0xa001	! bra 39c <__udivmoddi4+0x39c>
	.short 0x0009	! nop
	.short 0xe000	! mov #0,r0
	.short 0xe540	! mov #64,r5
	.short 0xed00	! mov #0,r13
	.short 0x35ec	! add r14,r5
	.short 0x5551	! mov.l @(4,r5),r5
	.short 0x2558	! tst r5,r5
	.short 0x8b01	! bf 3ac <__udivmoddi4+0x3ac>
	.short 0xa0cc	! bra 544 <__udivmoddi4+0x544>
	.short 0x0009	! nop
	.short 0x57e4	! mov.l @(16,r14),r7
	.short 0xe344	! mov #68,r3
	.short 0x33ec	! add r14,r3
	.short 0x1e72	! mov.l r7,@(8,r14)
	.short 0xa0c0	! bra 538 <__udivmoddi4+0x538>
	.short 0x0009	! nop
	.short 0x00ff	! mac.l @r15+,@r0+
	.short 0x0009	! nop
	.long	__udivsi3_i4@PLT
	.short 0xffff	! .word 0xffff
	.short 0x0000	! .word 0x0000
	.short 0xffff	! .word 0xffff
	.short 0x00ff	! mac.l @r15+,@r0+
	.long	__clz_tab@GOT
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
	.short 0x55e6	! mov.l @(24,r14),r5
	.short 0x6193	! mov r9,r1
	.short 0x57e6	! mov.l @(24,r14),r7
	.short 0x66a3	! mov r10,r6
	.short 0x655b	! neg r5,r5
	.short 0x50e4	! mov.l @(16,r14),r0
	.short 0x7520	! add #32,r5
	.short 0x625b	! neg r5,r2
	.short 0x1e55	! mov.l r5,@(20,r14)
	.short 0x412d	! shld r2,r1
	.short 0x4b7d	! shld r7,r11
	.short 0x2b1b	! or r1,r11
	.short 0x51e4	! mov.l @(16,r14),r1
	.short 0x4a7d	! shld r7,r10
	.short 0x407d	! shld r7,r0
	.short 0x412d	! shld r2,r1
	.short 0x1e04	! mov.l r0,@(16,r14)
	.short 0x2a1b	! or r1,r10
	.short 0x462d	! shld r2,r6
	.short 0x497d	! shld r7,r9
	.short 0x68b3	! mov r11,r8
	.short 0xc756	! mova 564 <__udivmoddi4+0x564>,r0
	.short 0xd355	! mov.l 564 <__udivmoddi4+0x564>,r3 ! 0 <__udivmoddi4>
	.short 0x6463	! mov r6,r4
	.short 0x61bd	! extu.w r11,r1
	.short 0x4829	! shlr16 r8
	.short 0x1e17	! mov.l r1,@(28,r14)
	.short 0x330c	! add r0,r3
	.short 0x6583	! mov r8,r5
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x075a	! sts fpul,r7
	.short 0x6463	! mov r6,r4
	.short 0x6583	! mov r8,r5
	.short 0x0787	! mul.l r8,r7
	.short 0x6763	! mov r6,r7
	.short 0x011a	! sts macl,r1
	.short 0x3718	! sub r1,r7
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x50e7	! mov.l @(28,r14),r0
	.short 0x61a3	! mov r10,r1
	.short 0x53e6	! mov.l @(24,r14),r3
	.short 0x217d	! xtrct r7,r1
	.short 0x0d5a	! sts fpul,r13
	.short 0x6713	! mov r1,r7
	.short 0x633b	! neg r3,r3
	.short 0x0d07	! mul.l r0,r13
	.short 0x1e38	! mov.l r3,@(32,r14)
	.short 0x021a	! sts macl,r2
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8907	! bt 458 <__udivmoddi4+0x458>
	.short 0x37bc	! add r11,r7
	.short 0x7dff	! add #-1,r13
	.short 0x37b2	! cmp/hs r11,r7
	.short 0x8b03	! bf 458 <__udivmoddi4+0x458>
	.short 0x3722	! cmp/hs r2,r7
	.short 0x8901	! bt 458 <__udivmoddi4+0x458>
	.short 0x7dff	! add #-1,r13
	.short 0x37bc	! add r11,r7
	.short 0xc742	! mova 564 <__udivmoddi4+0x564>,r0
	.short 0xd342	! mov.l 564 <__udivmoddi4+0x564>,r3 ! 0 <__udivmoddi4>
	.short 0x6583	! mov r8,r5
	.short 0x3728	! sub r2,r7
	.short 0x330c	! add r0,r3
	.short 0x6473	! mov r7,r4
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x065a	! sts fpul,r6
	.short 0x6473	! mov r7,r4
	.short 0x6583	! mov r8,r5
	.short 0x0687	! mul.l r8,r6
	.short 0x6673	! mov r7,r6
	.short 0x011a	! sts macl,r1
	.short 0x3618	! sub r1,r6
	.short 0x430b	! jsr @r3
	.short 0x0009	! nop
	.short 0x50e7	! mov.l @(28,r14),r0
	.short 0x4628	! shll16 r6
	.short 0x035a	! sts fpul,r3
	.short 0x61ad	! extu.w r10,r1
	.short 0x0307	! mul.l r0,r3
	.short 0x261b	! or r1,r6
	.short 0x021a	! sts macl,r2
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8907	! bt 49c <__udivmoddi4+0x49c>
	.short 0x36bc	! add r11,r6
	.short 0x73ff	! add #-1,r3
	.short 0x36b2	! cmp/hs r11,r6
	.short 0x8b03	! bf 49c <__udivmoddi4+0x49c>
	.short 0x3622	! cmp/hs r2,r6
	.short 0x8901	! bt 49c <__udivmoddi4+0x49c>
	.short 0x73ff	! add #-1,r3
	.short 0x36bc	! add r11,r6
	.short 0x60d3	! mov r13,r0
	.short 0x3628	! sub r2,r6
	.short 0x4028	! shll16 r0
	.short 0x6a63	! mov r6,r10
	.short 0x203b	! or r3,r0
	.short 0xd830	! mov.l 568 <__udivmoddi4+0x568>,r8 ! ffff
	.short 0x6303	! mov r0,r3
	.short 0x6193	! mov r9,r1
	.short 0x2389	! and r8,r3
	.short 0x6293	! mov r9,r2
	.short 0x2189	! and r8,r1
	.short 0x6703	! mov r0,r7
	.short 0x4229	! shlr16 r2
	.short 0x0317	! mul.l r1,r3
	.short 0x4729	! shlr16 r7
	.short 0x041a	! sts macl,r4
	.short 0x0327	! mul.l r2,r3
	.short 0x051a	! sts macl,r5
	.short 0x0717	! mul.l r1,r7
	.short 0x031a	! sts macl,r3
	.short 0x6143	! mov r4,r1
	.short 0x0727	! mul.l r2,r7
	.short 0x4129	! shlr16 r1
	.short 0x351c	! add r1,r5
	.short 0x353c	! add r3,r5
	.short 0x021a	! sts macl,r2
	.short 0x3532	! cmp/hs r3,r5
	.short 0x8901	! bt 4d8 <__udivmoddi4+0x4d8>
	.short 0xd125	! mov.l 56c <__udivmoddi4+0x56c>,r1 ! 10000
	.short 0x321c	! add r1,r2
	.short 0x6383	! mov r8,r3
	.short 0x6753	! mov r5,r7
	.short 0x2359	! and r5,r3
	.short 0x6143	! mov r4,r1
	.short 0x4729	! shlr16 r7
	.short 0x2189	! and r8,r1
	.short 0x4328	! shll16 r3
	.short 0x372c	! add r2,r7
	.short 0x331c	! add r1,r3
	.short 0x37a6	! cmp/hi r10,r7
	.short 0x8904	! bt 4f8 <__udivmoddi4+0x4f8>
	.short 0x37a0	! cmp/eq r10,r7
	.short 0x8b0a	! bf 508 <__udivmoddi4+0x508>
	.short 0x51e4	! mov.l @(16,r14),r1
	.short 0x3316	! cmp/hi r1,r3
	.short 0x8b07	! bf 508 <__udivmoddi4+0x508>
	.short 0x70ff	! add #-1,r0
	.short 0x6233	! mov r3,r2
	.short 0x3298	! sub r9,r2
	.short 0x3236	! cmp/hi r3,r2
	.short 0x37b8	! sub r11,r7
	.short 0x0129	! movt r1
	.short 0x6323	! mov r2,r3
	.short 0x3718	! sub r1,r7
	.short 0xe240	! mov #64,r2
	.short 0xed00	! mov #0,r13
	.short 0x32ec	! add r14,r2
	.short 0x5221	! mov.l @(4,r2),r2
	.short 0x2228	! tst r2,r2
	.short 0x8917	! bt 544 <__udivmoddi4+0x544>
	.short 0x51e4	! mov.l @(16,r14),r1
	.short 0x6a63	! mov r6,r10
	.short 0x3a78	! sub r7,r10
	.short 0x3138	! sub r3,r1
	.short 0x53e4	! mov.l @(16,r14),r3
	.short 0x3136	! cmp/hi r3,r1
	.short 0x0229	! movt r2
	.short 0x3a28	! sub r2,r10
	.short 0x62a3	! mov r10,r2
	.short 0x57e8	! mov.l @(32,r14),r7
	.short 0xe344	! mov #68,r3
	.short 0x55e5	! mov.l @(20,r14),r5
	.short 0x33ec	! add r14,r3
	.short 0x417d	! shld r7,r1
	.short 0x425d	! shld r5,r2
	.short 0x221b	! or r1,r2
	.short 0x4a7d	! shld r7,r10
	.short 0x1e22	! mov.l r2,@(8,r14)
	.short 0x1ea3	! mov.l r10,@(12,r14)
	.short 0x51e2	! mov.l @(8,r14),r1
	.short 0x52e3	! mov.l @(12,r14),r2
	.short 0x6332	! mov.l @r3,r3
	.short 0x2312	! mov.l r1,@r3
	.short 0x1321	! mov.l r2,@(4,r3)
	.short 0x2e02	! mov.l r0,@r14
	.short 0x1ed1	! mov.l r13,@(4,r14)
	.short 0x60e2	! mov.l @r14,r0
	.short 0x51e1	! mov.l @(4,r14),r1
	.short 0x7e24	! add #36,r14
	.short 0x6fe3	! mov r14,r15
	.short 0x4f26	! lds.l @r15+,pr
	.short 0x6ef6	! mov.l @r15+,r14
	.short 0x6df6	! mov.l @r15+,r13
	.short 0x6cf6	! mov.l @r15+,r12
	.short 0x6bf6	! mov.l @r15+,r11
	.short 0x6af6	! mov.l @r15+,r10
	.short 0x69f6	! mov.l @r15+,r9
	.short 0x68f6	! mov.l @r15+,r8
	.short 0x000b	! rts
	.short 0x0009	! nop
	.long	__udivsi3_i4@PLT
	.short 0xffff	! .word 0xffff
	.short 0x0000	! .word 0x0000
	.short 0x0000	! .word 0x0000
	.short 0x0001	! .word 0x0001
	.size	__udivmoddi4,.-__udivmoddi4
	.section	.rodata
	.align 2
	.global	__clz_tab
	.hidden	__clz_tab
	.type	__clz_tab,@object
	.size	__clz_tab,256
__clz_tab:
	.byte	0,1,2,2,3,3,3,3,4,4,4,4,4,4,4,4
	.byte	5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5
	.byte	6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6
	.byte	6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6
	.byte	7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7
	.byte	7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7
	.byte	7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7
	.byte	7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
	.byte	8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8

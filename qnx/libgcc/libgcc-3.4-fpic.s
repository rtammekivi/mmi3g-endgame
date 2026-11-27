	.text
	.align 5
	.global	__ashldi3
	.type	__ashldi3,@function
__ashldi3:
	.short	0x2f86	! mov.l r8,@-r15
	.short	0x2668	! tst r6,r6
	.short	0x2fe6	! mov.l r14,@-r15
	.short	0x6043	! mov r4,r0
	.short	0x4f22	! sts.l pr,@-r15
	.short	0x6153	! mov r5,r1
	.short	0x6ef3	! mov r15,r14
	.short	0x890e	! bt 0xbc2e
	.short	0x616b	! neg r6,r1
	.short	0x7120	! add #32,r1
	.short	0x4115	! cmp/pl r1
	.short	0x8b13	! bf 0xbc40
	.short	0x611b	! neg r1,r1
	.short	0x6243	! mov r4,r2
	.short	0x421d	! shld r1,r2
	.short	0x6153	! mov r5,r1
	.short	0x416d	! shld r6,r1
	.short	0x6743	! mov r4,r7
	.short	0x6813	! mov r1,r8
	.short	0x476d	! shld r6,r7
	.short	0x282b	! or r2,r8
	.short	0x6073	! mov r7,r0
	.short	0x6183	! mov r8,r1
	.short	0x6fe3	! mov r14,r15
	.short	0x4f26	! lds.l @r15+,pr
	.short	0x6ef6	! mov.l @r15+,r14
	.short	0x68f6	! mov.l @r15+,r8
	.short	0x000b	! rts
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x611b	! neg r1,r1
	.short	0x6843	! mov r4,r8
	.short	0x481d	! shld r1,r8
	.short	0xe700	! mov #0,r7
	.short	0x6183	! mov r8,r1
	.short	0x6073	! mov r7,r0
	.short	0xafef	! bra 0xbc2e
	.short	0x0009	! nop
	.size	__ashldi3,.-__ashldi3
	.align 5
	.global	__divdi3_i4
	.type	__divdi3_i4,@function
__divdi3_i4:
	.short	0x2f86	! mov.l r8,@-r15
	.short	0xc71f	! mova 0xbce0,r0
	.short	0x2f96	! mov.l r9,@-r15
	.short	0x4511	! cmp/pz r5
	.short	0x2fa6	! mov.l r10,@-r15
	.short	0xea00	! mov #0,r10
	.short	0x2fc6	! mov.l r12,@-r15
	.short	0x2fe6	! mov.l r14,@-r15
	.short	0x4f22	! sts.l pr,@-r15
	.short	0xdc1b	! mov.l 0xbce0,r12
	.short	0x6ef3	! mov r15,r14
	.short	0x3c0c	! add r0,r12
	.short	0x8b22	! bf 0xbcc0
	.short	0x4711	! cmp/pz r7
	.short	0x8b28	! bf 0xbcd0
	.short	0xd219	! mov.l 0xbce4,r2
	.short	0x7ffc	! add #-4,r15
	.short	0xe100	! mov #0,r1
	.short	0x2f12	! mov.l r1,@r15
	.short	0x0203	! bsrf r2
.Lgccbc86:
	.short	0x0009	! nop
	.short	0x2aa8	! tst r10,r10
	.short	0x7f04	! add #4,r15
	.short	0x8902	! bt 0xbc96
	.short	0x0008	! clrt
	.short	0x600a	! negc r0,r0
	.short	0x611a	! negc r1,r1
	.short	0x6fe3	! mov r14,r15
	.short	0x4f26	! lds.l @r15+,pr
	.short	0x6ef6	! mov.l @r15+,r14
	.short	0x6cf6	! mov.l @r15+,r12
	.short	0x6af6	! mov.l @r15+,r10
	.short	0x69f6	! mov.l @r15+,r9
	.short	0x68f6	! mov.l @r15+,r8
	.short	0x000b	! rts
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0008	! clrt
	.short	0x614a	! negc r4,r1
	.short	0x625a	! negc r5,r2
	.short	0xeaff	! mov #-1,r10
	.short	0x4711	! cmp/pz r7
	.short	0x6413	! mov r1,r4
	.short	0x6523	! mov r2,r5
	.short	0x89d6	! bt 0xbc7e
	.short	0x0008	! clrt
	.short	0x686a	! negc r6,r8
	.short	0x697a	! negc r7,r9
	.short	0x6683	! mov r8,r6
	.short	0x6aa7	! not r10,r10
	.short	0x6793	! mov r9,r7
	.short	0xafcf	! bra 0xbc7e
	.short	0x0009	! nop
	.long	_GLOBAL_OFFSET_TABLE_
	.long	__udivmoddi4@PLT-(.Lgccbc86+2-(.))
	.size	__divdi3_i4,.-__divdi3_i4
	.align 5
	.global	__udivdi3_i4
	.type	__udivdi3_i4,@function
__udivdi3_i4:
	.short	0x2fc6	! mov.l r12,@-r15
	.short	0xc709	! mova 0xbd28,r0
	.short	0x2fe6	! mov.l r14,@-r15
	.short	0xe100	! mov #0,r1
	.short	0x4f22	! sts.l pr,@-r15
	.short	0xd208	! mov.l 0xbd2c,r2
	.short	0x6ef3	! mov r15,r14
	.short	0xdc06	! mov.l 0xbd28,r12
	.short	0x7ffc	! add #-4,r15
	.short	0x2f12	! mov.l r1,@r15
	.short	0x3c0c	! add r0,r12
	.short	0x0203	! bsrf r2
.Lgccbd16:
	.short	0x0009	! nop
	.short	0x6fe3	! mov r14,r15
	.short	0x4f26	! lds.l @r15+,pr
	.short	0x6ef6	! mov.l @r15+,r14
	.short	0x6cf6	! mov.l @r15+,r12
	.short	0x000b	! rts
	.short	0x0009	! nop
	.short	0x0009	! nop
	.long	_GLOBAL_OFFSET_TABLE_
	.long	__udivmoddi4@PLT-(.Lgccbd16+2-(.))
	.size	__udivdi3_i4,.-__udivdi3_i4
	.align 5
	.global	__udivmoddi4
	.type	__udivmoddi4,@function
__udivmoddi4:
	.short	0x2f86	! mov.l r8,@-r15
	.short	0xc7c1	! mova 0xc048,r0
	.short	0x2f96	! mov.l r9,@-r15
	.short	0x2778	! tst r7,r7
	.short	0x2fa6	! mov.l r10,@-r15
	.short	0xe100	! mov #0,r1
	.short	0x2fb6	! mov.l r11,@-r15
	.short	0x6973	! mov r7,r9
	.short	0x2fc6	! mov.l r12,@-r15
	.short	0x6b63	! mov r6,r11
	.short	0x2fd6	! mov.l r13,@-r15
	.short	0x6853	! mov r5,r8
	.short	0x2fe6	! mov.l r14,@-r15
	.short	0x4f22	! sts.l pr,@-r15
	.short	0xdcba	! mov.l 0xc048,r12
	.short	0x7fe0	! add #-32,r15
	.short	0x6ef3	! mov r15,r14
	.short	0x1e11	! mov.l r1,@(4,r14)
	.short	0x3c0c	! add r0,r12
	.short	0x1e42	! mov.l r4,@(8,r14)
	.short	0xe000	! mov #0,r0
	.short	0x2e02	! mov.l r0,@r14
	.short	0x8901	! bt 0xbd72
	.short	0xa077	! bra 0xbe60
	.short	0x0009	! nop
	.short	0x3656	! cmp/hi r5,r6
	.short	0x8901	! bt 0xbd7a
	.short	0xa0d3	! bra 0xbf20
	.short	0x0009	! nop
	.short	0xd1b4	! mov.l 0xc04c,r1
	.short	0x6263	! mov r6,r2
	.short	0x3616	! cmp/hi r1,r6
	.short	0x8901	! bt 0xbd86
	.short	0xa23d	! bra 0xc200
	.short	0x0009	! nop
	.short	0xd1b2	! mov.l 0xc050,r1
	.short	0x3616	! cmp/hi r1,r6
	.short	0xe610	! mov #16,r6
	.short	0x8b00	! bf 0xbd90
	.short	0xe618	! mov #24,r6
	.short	0xd0b0	! mov.l 0xc054,r0
	.short	0x616b	! neg r6,r1
	.short	0x421d	! shld r1,r2
	.short	0x01ce	! mov.l @(r0,r12),r1
	.short	0x6013	! mov r1,r0
	.short	0x012c	! mov.b @(r0,r2),r1
	.short	0x611c	! extu.b r1,r1
	.short	0x316c	! add r6,r1
	.short	0x6a1b	! neg r1,r10
	.short	0x7a20	! add #32,r10
	.short	0x2aa8	! tst r10,r10
	.short	0x890b	! bt 0xbdc0
	.short	0x53e2	! mov.l @(8,r14),r3
	.short	0x62a3	! mov r10,r2
	.short	0x55e2	! mov.l @(8,r14),r5
	.short	0x72e0	! add #-32,r2
	.short	0x6183	! mov r8,r1
	.short	0x432d	! shld r2,r3
	.short	0x41ad	! shld r10,r1
	.short	0x45ad	! shld r10,r5
	.short	0x6813	! mov r1,r8
	.short	0x4bad	! shld r10,r11
	.short	0x1e52	! mov.l r5,@(8,r14)
	.short	0x283b	! or r3,r8
	.short	0xd0a5	! mov.l 0xc058,r0
	.short	0x69b3	! mov r11,r9
	.short	0x4929	! shlr16 r9
	.short	0x6483	! mov r8,r4
	.short	0x02ce	! mov.l @(r0,r12),r2
	.short	0x6593	! mov r9,r5
	.short	0x6783	! mov r8,r7
	.short	0x6dbd	! extu.w r11,r13
	.short	0x420b	! jsr @r2
	.short	0x0009	! nop
	.short	0x035a	! sts fpul,r3
	.short	0x6483	! mov r8,r4
	.short	0x6593	! mov r9,r5
	.short	0x0397	! mul.l r9,r3
	.short	0x011a	! sts macl,r1
	.short	0x3718	! sub r1,r7
	.short	0x420b	! jsr @r2
	.short	0x0009	! nop
	.short	0x065a	! sts fpul,r6
	.short	0x50e2	! mov.l @(8,r14),r0
	.short	0x06d7	! mul.l r13,r6
	.short	0x207d	! xtrct r7,r0
	.short	0x6703	! mov r0,r7
	.short	0x031a	! sts macl,r3
	.short	0x3032	! cmp/hs r3,r0
	.short	0x8907	! bt 0xbe04
	.short	0x37bc	! add r11,r7
	.short	0x37b2	! cmp/hs r11,r7
	.short	0x76ff	! add #-1,r6
	.short	0x8b03	! bf 0xbe04
	.short	0x3732	! cmp/hs r3,r7
	.short	0x8901	! bt 0xbe04
	.short	0xa29e	! bra 0xc340
	.short	0x0009	! nop
	.short	0xd094	! mov.l 0xc058,r0
	.short	0x3738	! sub r3,r7
	.short	0x6473	! mov r7,r4
	.short	0x6593	! mov r9,r5
	.short	0x03ce	! mov.l @(r0,r12),r3
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x025a	! sts fpul,r2
	.short	0x6473	! mov r7,r4
	.short	0x6593	! mov r9,r5
	.short	0x0297	! mul.l r9,r2
	.short	0x6273	! mov r7,r2
	.short	0x011a	! sts macl,r1
	.short	0x3218	! sub r1,r2
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x075a	! sts fpul,r7
	.short	0xe008	! mov #8,r0
	.short	0x00ed	! mov.w @(r0,r14),r0
	.short	0x4228	! shll16 r2
	.short	0x07d7	! mul.l r13,r7
	.short	0x610d	! extu.w r0,r1
	.short	0x221b	! or r1,r2
	.short	0x031a	! sts macl,r3
	.short	0x3232	! cmp/hs r3,r2
	.short	0x8907	! bt 0xbe48
	.short	0x32bc	! add r11,r2
	.short	0x32b2	! cmp/hs r11,r2
	.short	0x77ff	! add #-1,r7
	.short	0x8b03	! bf 0xbe48
	.short	0x3232	! cmp/hs r3,r2
	.short	0x8901	! bt 0xbe48
	.short	0x77ff	! add #-1,r7
	.short	0x32bc	! add r11,r2
	.short	0x6163	! mov r6,r1
	.short	0x4128	! shll16 r1
	.short	0x6d13	! mov r1,r13
	.short	0x3238	! sub r3,r2
	.short	0x2d7b	! or r7,r13
	.short	0xe100	! mov #0,r1
	.short	0x1e22	! mov.l r2,@(8,r14)
	.short	0x1e13	! mov.l r1,@(12,r14)
	.short	0xa0cd	! bra 0xbff6
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x3756	! cmp/hi r5,r7
	.short	0x8b1d	! bf 0xbea0
	.short	0xe040	! mov #64,r0
	.short	0x03ee	! mov.l @(r0,r14),r3
	.short	0xed00	! mov #0,r13
	.short	0x1ed3	! mov.l r13,@(12,r14)
	.short	0x2338	! tst r3,r3
	.short	0x8906	! bt 0xbe7e
	.short	0x2e42	! mov.l r4,@r14
	.short	0x6233	! mov r3,r2
	.short	0x1e51	! mov.l r5,@(4,r14)
	.short	0x60e2	! mov.l @r14,r0
	.short	0x51e1	! mov.l @(4,r14),r1
	.short	0x2202	! mov.l r0,@r2
	.short	0x1211	! mov.l r1,@(4,r2)
	.short	0x51e3	! mov.l @(12,r14),r1
	.short	0x7e20	! add #32,r14
	.short	0x60d3	! mov r13,r0
	.short	0x6fe3	! mov r14,r15
	.short	0x4f26	! lds.l @r15+,pr
	.short	0x6ef6	! mov.l @r15+,r14
	.short	0x6df6	! mov.l @r15+,r13
	.short	0x6cf6	! mov.l @r15+,r12
	.short	0x6bf6	! mov.l @r15+,r11
	.short	0x6af6	! mov.l @r15+,r10
	.short	0x69f6	! mov.l @r15+,r9
	.short	0x68f6	! mov.l @r15+,r8
	.short	0x000b	! rts
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0xd16a	! mov.l 0xc04c,r1
	.short	0x3716	! cmp/hi r1,r7
	.short	0x8901	! bt 0xbeaa
	.short	0xa0db	! bra 0xc060
	.short	0x0009	! nop
	.short	0xd169	! mov.l 0xc050,r1
	.short	0xe310	! mov #16,r3
	.short	0x3716	! cmp/hi r1,r7
	.short	0x8b00	! bf 0xbeb4
	.short	0xe318	! mov #24,r3
	.short	0xd067	! mov.l 0xc054,r0
	.short	0x613b	! neg r3,r1
	.short	0x6293	! mov r9,r2
	.short	0x421d	! shld r1,r2
	.short	0x01ce	! mov.l @(r0,r12),r1
	.short	0x6013	! mov r1,r0
	.short	0x012c	! mov.b @(r0,r2),r1
	.short	0x611c	! extu.b r1,r1
	.short	0x313c	! add r3,r1
	.short	0x6a1b	! neg r1,r10
	.short	0x7a20	! add #32,r10
	.short	0x2aa8	! tst r10,r10
	.short	0x8901	! bt 0xbed2
	.short	0xa0dc	! bra 0xc08a
	.short	0x0009	! nop
	.short	0x52e2	! mov.l @(8,r14),r2
	.short	0x3896	! cmp/hi r9,r8
	.short	0x0129	! movt r1
	.short	0xed00	! mov #0,r13
	.short	0x32b2	! cmp/hs r11,r2
	.short	0x0229	! movt r2
	.short	0x212b	! or r2,r1
	.short	0x2118	! tst r1,r1
	.short	0x890a	! bt 0xbefa
	.short	0x53e2	! mov.l @(8,r14),r3
	.short	0x6283	! mov r8,r2
	.short	0x55e2	! mov.l @(8,r14),r5
	.short	0x3298	! sub r9,r2
	.short	0x33b8	! sub r11,r3
	.short	0x6823	! mov r2,r8
	.short	0x3356	! cmp/hi r5,r3
	.short	0x1e32	! mov.l r3,@(8,r14)
	.short	0x0129	! movt r1
	.short	0x3818	! sub r1,r8
	.short	0xed01	! mov #1,r13
	.short	0xe000	! mov #0,r0
	.short	0x1e03	! mov.l r0,@(12,r14)
	.short	0xe040	! mov #64,r0
	.short	0x01ee	! mov.l @(r0,r14),r1
	.short	0x2118	! tst r1,r1
	.short	0x89bb	! bt 0xbe7e
	.short	0x52e2	! mov.l @(8,r14),r2
	.short	0x1e81	! mov.l r8,@(4,r14)
	.short	0x2e22	! mov.l r2,@r14
	.short	0xe240	! mov #64,r2
	.short	0x32ec	! add r14,r2
	.short	0x60e2	! mov.l @r14,r0
	.short	0x51e1	! mov.l @(4,r14),r1
	.short	0x5220	! mov.l @(0,r2),r2
	.short	0xafb0	! bra 0xbe7a
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x2668	! tst r6,r6
	.short	0x8b01	! bf 0xbf28
	.short	0xa07c	! bra 0xc020
	.short	0x0009	! nop
	.short	0xd148	! mov.l 0xc04c,r1
	.short	0x3b16	! cmp/hi r1,r11
	.short	0x8b01	! bf 0xbf32
	.short	0xa083	! bra 0xc038
	.short	0x0009	! nop
	.short	0x9188	! mov.w 0xc046,r1
	.short	0xe003	! mov #3,r0
	.short	0x3b16	! cmp/hi r1,r11
	.short	0x0129	! movt r1
	.short	0x6313	! mov r1,r3
	.short	0x430d	! shld r0,r3
	.short	0xd045	! mov.l 0xc054,r0
	.short	0x613b	! neg r3,r1
	.short	0x62b3	! mov r11,r2
	.short	0x421d	! shld r1,r2
	.short	0x01ce	! mov.l @(r0,r12),r1
	.short	0x6013	! mov r1,r0
	.short	0x012c	! mov.b @(r0,r2),r1
	.short	0x611c	! extu.b r1,r1
	.short	0x313c	! add r3,r1
	.short	0x6a1b	! neg r1,r10
	.short	0x7a20	! add #32,r10
	.short	0x2aa8	! tst r10,r10
	.short	0x8901	! bt 0xbf5c
	.short	0xa172	! bra 0xc240
	.short	0x0009	! nop
	.short	0xe101	! mov #1,r1
	.short	0x69b3	! mov r11,r9
	.short	0x38b8	! sub r11,r8
	.short	0x1e13	! mov.l r1,@(12,r14)
	.short	0x4929	! shlr16 r9
	.short	0xd03c	! mov.l 0xc058,r0
	.short	0x6483	! mov r8,r4
	.short	0x6593	! mov r9,r5
	.short	0x6783	! mov r8,r7
	.short	0x02ce	! mov.l @(r0,r12),r2
	.short	0x6dbd	! extu.w r11,r13
	.short	0x420b	! jsr @r2
	.short	0x0009	! nop
	.short	0x035a	! sts fpul,r3
	.short	0x6483	! mov r8,r4
	.short	0x6593	! mov r9,r5
	.short	0x0397	! mul.l r9,r3
	.short	0x011a	! sts macl,r1
	.short	0x3718	! sub r1,r7
	.short	0x420b	! jsr @r2
	.short	0x0009	! nop
	.short	0x065a	! sts fpul,r6
	.short	0x50e2	! mov.l @(8,r14),r0
	.short	0x06d7	! mul.l r13,r6
	.short	0x207d	! xtrct r7,r0
	.short	0x6703	! mov r0,r7
	.short	0x031a	! sts macl,r3
	.short	0x3032	! cmp/hs r3,r0
	.short	0x8907	! bt 0xbfa6
	.short	0x37bc	! add r11,r7
	.short	0x37b2	! cmp/hs r11,r7
	.short	0x76ff	! add #-1,r6
	.short	0x8b03	! bf 0xbfa6
	.short	0x3732	! cmp/hs r3,r7
	.short	0x8901	! bt 0xbfa6
	.short	0xa1dd	! bra 0xc360
	.short	0x0009	! nop
	.short	0xd02c	! mov.l 0xc058,r0
	.short	0x3738	! sub r3,r7
	.short	0x6473	! mov r7,r4
	.short	0x6593	! mov r9,r5
	.short	0x03ce	! mov.l @(r0,r12),r3
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x025a	! sts fpul,r2
	.short	0x6473	! mov r7,r4
	.short	0x6593	! mov r9,r5
	.short	0x0297	! mul.l r9,r2
	.short	0x6273	! mov r7,r2
	.short	0x011a	! sts macl,r1
	.short	0x3218	! sub r1,r2
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x075a	! sts fpul,r7
	.short	0xe008	! mov #8,r0
	.short	0x00ed	! mov.w @(r0,r14),r0
	.short	0x4228	! shll16 r2
	.short	0x07d7	! mul.l r13,r7
	.short	0x610d	! extu.w r0,r1
	.short	0x221b	! or r1,r2
	.short	0x031a	! sts macl,r3
	.short	0x3232	! cmp/hs r3,r2
	.short	0x8907	! bt 0xbfea
	.short	0x32bc	! add r11,r2
	.short	0x32b2	! cmp/hs r11,r2
	.short	0x77ff	! add #-1,r7
	.short	0x8b03	! bf 0xbfea
	.short	0x3232	! cmp/hs r3,r2
	.short	0x8901	! bt 0xbfea
	.short	0xa19b	! bra 0xc320
	.short	0x0009	! nop
	.short	0x6163	! mov r6,r1
	.short	0x3238	! sub r3,r2
	.short	0x4128	! shll16 r1
	.short	0x1e22	! mov.l r2,@(8,r14)
	.short	0x6d13	! mov r1,r13
	.short	0x2d7b	! or r7,r13
	.short	0xe040	! mov #64,r0
	.short	0x01ee	! mov.l @(r0,r14),r1
	.short	0x2118	! tst r1,r1
	.short	0x8b01	! bf 0xc002
	.short	0xaf3e	! bra 0xbe7e
	.short	0x0009	! nop
	.short	0x52e2	! mov.l @(8,r14),r2
	.short	0x61ab	! neg r10,r1
	.short	0xe300	! mov #0,r3
	.short	0x1e31	! mov.l r3,@(4,r14)
	.short	0x421d	! shld r1,r2
	.short	0x51e1	! mov.l @(4,r14),r1
	.short	0x2e22	! mov.l r2,@r14
	.short	0xe240	! mov #64,r2
	.short	0x32ec	! add r14,r2
	.short	0x60e2	! mov.l @r14,r0
	.short	0x5220	! mov.l @(0,r2),r2
	.short	0xaf2f	! bra 0xbe7a
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0xd00d	! mov.l 0xc058,r0
	.short	0xe401	! mov #1,r4
	.short	0xe500	! mov #0,r5
	.short	0x02ce	! mov.l @(r0,r12),r2
	.short	0x420b	! jsr @r2
	.short	0x0009	! nop
	.short	0x0b5a	! sts fpul,r11
	.short	0xd107	! mov.l 0xc04c,r1
	.short	0x3b16	! cmp/hi r1,r11
	.short	0x8901	! bt 0xc038
	.short	0xaf7d	! bra 0xbf32
	.short	0x0009	! nop
	.short	0xd105	! mov.l 0xc050,r1
	.short	0xe310	! mov #16,r3
	.short	0x3b16	! cmp/hi r1,r11
	.short	0x8b00	! bf 0xc042
	.short	0xe318	! mov #24,r3
	.short	0xaf7c	! bra 0xbf3e
	.short	0x0009	! nop
	.short	0x00ff	! mac.l @r15+,@r0+
	.long	_GLOBAL_OFFSET_TABLE_
	.long	0x0000ffff
	.long	0x00ffffff
	.long	__clz_tab@GOT
	.long	__udivsi3_i4@GOT
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x91d6	! mov.w 0xc210,r1
	.short	0xe503	! mov #3,r5
	.short	0xd06b	! mov.l 0xc214,r0
	.short	0x6293	! mov r9,r2
	.short	0x3716	! cmp/hi r1,r7
	.short	0x0129	! movt r1
	.short	0x6313	! mov r1,r3
	.short	0x435d	! shld r5,r3
	.short	0x613b	! neg r3,r1
	.short	0x421d	! shld r1,r2
	.short	0x01ce	! mov.l @(r0,r12),r1
	.short	0x6013	! mov r1,r0
	.short	0x012c	! mov.b @(r0,r2),r1
	.short	0x611c	! extu.b r1,r1
	.short	0x313c	! add r3,r1
	.short	0x6a1b	! neg r1,r10
	.short	0x7a20	! add #32,r10
	.short	0x2aa8	! tst r10,r10
	.short	0x8b01	! bf 0xc08a
	.short	0xaf24	! bra 0xbed2
	.short	0x0009	! nop
	.short	0x63ab	! neg r10,r3
	.short	0x50e2	! mov.l @(8,r14),r0
	.short	0x1e37	! mov.l r3,@(28,r14)
	.short	0x7320	! add #32,r3
	.short	0x1e34	! mov.l r3,@(16,r14)
	.short	0x61b3	! mov r11,r1
	.short	0x55e4	! mov.l @(16,r14),r5
	.short	0x6393	! mov r9,r3
	.short	0x40ad	! shld r10,r0
	.short	0x6683	! mov r8,r6
	.short	0x625b	! neg r5,r2
	.short	0x412d	! shld r2,r1
	.short	0x43ad	! shld r10,r3
	.short	0x6933	! mov r3,r9
	.short	0x291b	! or r1,r9
	.short	0x51e2	! mov.l @(8,r14),r1
	.short	0x6383	! mov r8,r3
	.short	0x1e02	! mov.l r0,@(8,r14)
	.short	0x43ad	! shld r10,r3
	.short	0xd059	! mov.l 0xc218,r0
	.short	0x6833	! mov r3,r8
	.short	0x412d	! shld r2,r1
	.short	0x6d93	! mov r9,r13
	.short	0x03ce	! mov.l @(r0,r12),r3
	.short	0x462d	! shld r2,r6
	.short	0x4d29	! shlr16 r13
	.short	0x6463	! mov r6,r4
	.short	0x281b	! or r1,r8
	.short	0x65d3	! mov r13,r5
	.short	0x619d	! extu.w r9,r1
	.short	0x6763	! mov r6,r7
	.short	0x1e15	! mov.l r1,@(20,r14)
	.short	0x4bad	! shld r10,r11
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x025a	! sts fpul,r2
	.short	0x6463	! mov r6,r4
	.short	0x65d3	! mov r13,r5
	.short	0x02d7	! mul.l r13,r2
	.short	0x1e26	! mov.l r2,@(24,r14)
	.short	0x011a	! sts macl,r1
	.short	0x3718	! sub r1,r7
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x53e5	! mov.l @(20,r14),r3
	.short	0x6583	! mov r8,r5
	.short	0x257d	! xtrct r7,r5
	.short	0x0237	! mul.l r3,r2
	.short	0x6753	! mov r5,r7
	.short	0x061a	! sts macl,r6
	.short	0x3562	! cmp/hs r6,r5
	.short	0x8909	! bt 0xc106
	.short	0x379c	! add r9,r7
	.short	0x72ff	! add #-1,r2
	.short	0x3792	! cmp/hs r9,r7
	.short	0x1e26	! mov.l r2,@(24,r14)
	.short	0x8b04	! bf 0xc106
	.short	0x3762	! cmp/hs r6,r7
	.short	0x8902	! bt 0xc106
	.short	0x72ff	! add #-1,r2
	.short	0x1e26	! mov.l r2,@(24,r14)
	.short	0x379c	! add r9,r7
	.short	0xd044	! mov.l 0xc218,r0
	.short	0x3768	! sub r6,r7
	.short	0x6473	! mov r7,r4
	.short	0x65d3	! mov r13,r5
	.short	0x03ce	! mov.l @(r0,r12),r3
	.short	0x6a73	! mov r7,r10
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x025a	! sts fpul,r2
	.short	0x6473	! mov r7,r4
	.short	0x65d3	! mov r13,r5
	.short	0x02d7	! mul.l r13,r2
	.short	0x011a	! sts macl,r1
	.short	0x3a18	! sub r1,r10
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x075a	! sts fpul,r7
	.short	0x62a3	! mov r10,r2
	.short	0x50e5	! mov.l @(20,r14),r0
	.short	0x4228	! shll16 r2
	.short	0x618d	! extu.w r8,r1
	.short	0x6a23	! mov r2,r10
	.short	0x0707	! mul.l r0,r7
	.short	0x2a1b	! or r1,r10
	.short	0x061a	! sts macl,r6
	.short	0x3a62	! cmp/hs r6,r10
	.short	0x8905	! bt 0xc148
	.short	0x3a9c	! add r9,r10
	.short	0x3a92	! cmp/hs r9,r10
	.short	0x77ff	! add #-1,r7
	.short	0x8b01	! bf 0xc148
	.short	0xa0dc	! bra 0xc300
	.short	0x0009	! nop
	.short	0x51e6	! mov.l @(24,r14),r1
	.short	0x62b3	! mov r11,r2
	.short	0xd533	! mov.l 0xc21c,r5
	.short	0x63b3	! mov r11,r3
	.short	0x4128	! shll16 r1
	.short	0x6d13	! mov r1,r13
	.short	0x2d7b	! or r7,r13
	.short	0x2259	! and r5,r2
	.short	0x61d3	! mov r13,r1
	.short	0x2159	! and r5,r1
	.short	0x67d3	! mov r13,r7
	.short	0x0127	! mul.l r2,r1
	.short	0x4329	! shlr16 r3
	.short	0x4729	! shlr16 r7
	.short	0x001a	! sts macl,r0
	.short	0x0137	! mul.l r3,r1
	.short	0x3a68	! sub r6,r10
	.short	0x6103	! mov r0,r1
	.short	0x4129	! shlr16 r1
	.short	0x68a3	! mov r10,r8
	.short	0x061a	! sts macl,r6
	.short	0x0727	! mul.l r2,r7
	.short	0x361c	! add r1,r6
	.short	0x021a	! sts macl,r2
	.short	0x0737	! mul.l r3,r7
	.short	0x362c	! add r2,r6
	.short	0x3622	! cmp/hs r2,r6
	.short	0x031a	! sts macl,r3
	.short	0x8901	! bt 0xc186
	.short	0xd127	! mov.l 0xc220,r1
	.short	0x331c	! add r1,r3
	.short	0x6163	! mov r6,r1
	.short	0x4129	! shlr16 r1
	.short	0x6413	! mov r1,r4
	.short	0x6163	! mov r6,r1
	.short	0x343c	! add r3,r4
	.short	0x6203	! mov r0,r2
	.short	0x2159	! and r5,r1
	.short	0x3486	! cmp/hi r8,r4
	.short	0x4128	! shll16 r1
	.short	0x2259	! and r5,r2
	.short	0x6713	! mov r1,r7
	.short	0x372c	! add r2,r7
	.short	0x8907	! bt 0xc1b0
	.short	0x52e2	! mov.l @(8,r14),r2
	.short	0x3480	! cmp/eq r8,r4
	.short	0x0129	! movt r1
	.short	0x3726	! cmp/hi r2,r7
	.short	0x0229	! movt r2
	.short	0x2129	! and r2,r1
	.short	0x2118	! tst r1,r1
	.short	0x8909	! bt 0xc1c4
	.short	0x6373	! mov r7,r3
	.short	0x33b8	! sub r11,r3
	.short	0x6243	! mov r4,r2
	.short	0x3376	! cmp/hi r7,r3
	.short	0x3298	! sub r9,r2
	.short	0x0129	! movt r1
	.short	0x6423	! mov r2,r4
	.short	0x7dff	! add #-1,r13
	.short	0x3418	! sub r1,r4
	.short	0x6733	! mov r3,r7
	.short	0xe040	! mov #64,r0
	.short	0x05ee	! mov.l @(r0,r14),r5
	.short	0xe300	! mov #0,r3
	.short	0x1e33	! mov.l r3,@(12,r14)
	.short	0x2558	! tst r5,r5
	.short	0x8b01	! bf 0xc1d4
	.short	0xae55	! bra 0xbe7e
	.short	0x0009	! nop
	.short	0x52e2	! mov.l @(8,r14),r2
	.short	0x63a3	! mov r10,r3
	.short	0x50e2	! mov.l @(8,r14),r0
	.short	0x3348	! sub r4,r3
	.short	0x3278	! sub r7,r2
	.short	0x6833	! mov r3,r8
	.short	0x55e7	! mov.l @(28,r14),r5
	.short	0x3206	! cmp/hi r0,r2
	.short	0x53e4	! mov.l @(16,r14),r3
	.short	0x0129	! movt r1
	.short	0x3818	! sub r1,r8
	.short	0x6183	! mov r8,r1
	.short	0x425d	! shld r5,r2
	.short	0x413d	! shld r3,r1
	.short	0x212b	! or r2,r1
	.short	0x485d	! shld r5,r8
	.short	0x2e12	! mov.l r1,@r14
	.short	0x1e81	! mov.l r8,@(4,r14)
	.short	0xae88	! bra 0xbf0c
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x9106	! mov.w 0xc210,r1
	.short	0xe303	! mov #3,r3
	.short	0x3616	! cmp/hi r1,r6
	.short	0x0129	! movt r1
	.short	0x6613	! mov r1,r6
	.short	0x463d	! shld r3,r6
	.short	0xadc0	! bra 0xbd90
	.short	0x0009	! nop
	.short	0x00ff	! mac.l @r15+,@r0+
	.short	0x0009	! nop
	.long	__clz_tab@GOT
	.long	__udivsi3_i4@GOT
	.long	0x0000ffff
	.long	0x00010000
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x53e2	! mov.l @(8,r14),r3
	.short	0x61a3	! mov r10,r1
	.short	0xd048	! mov.l 0xc368,r0
	.short	0x71e0	! add #-32,r1
	.short	0x431d	! shld r1,r3
	.short	0x6283	! mov r8,r2
	.short	0x42ad	! shld r10,r2
	.short	0x6683	! mov r8,r6
	.short	0x55e2	! mov.l @(8,r14),r5
	.short	0x6823	! mov r2,r8
	.short	0x283b	! or r3,r8
	.short	0x03ce	! mov.l @(r0,r12),r3
	.short	0x4bad	! shld r10,r11
	.short	0x461d	! shld r1,r6
	.short	0x69b3	! mov r11,r9
	.short	0x45ad	! shld r10,r5
	.short	0x6463	! mov r6,r4
	.short	0x4929	! shlr16 r9
	.short	0x1e52	! mov.l r5,@(8,r14)
	.short	0x6593	! mov r9,r5
	.short	0x6763	! mov r6,r7
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x025a	! sts fpul,r2
	.short	0x6463	! mov r6,r4
	.short	0x6593	! mov r9,r5
	.short	0x6dbd	! extu.w r11,r13
	.short	0x0297	! mul.l r9,r2
	.short	0x011a	! sts macl,r1
	.short	0x3718	! sub r1,r7
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x065a	! sts fpul,r6
	.short	0x6083	! mov r8,r0
	.short	0x207d	! xtrct r7,r0
	.short	0x6703	! mov r0,r7
	.short	0x06d7	! mul.l r13,r6
	.short	0x031a	! sts macl,r3
	.short	0x3032	! cmp/hs r3,r0
	.short	0x8907	! bt 0xc2a0
	.short	0x37bc	! add r11,r7
	.short	0x37b2	! cmp/hs r11,r7
	.short	0x76ff	! add #-1,r6
	.short	0x8b03	! bf 0xc2a0
	.short	0x3732	! cmp/hs r3,r7
	.short	0x8901	! bt 0xc2a0
	.short	0x76ff	! add #-1,r6
	.short	0x37bc	! add r11,r7
	.short	0xd031	! mov.l 0xc368,r0
	.short	0x3738	! sub r3,r7
	.short	0x6473	! mov r7,r4
	.short	0x6593	! mov r9,r5
	.short	0x03ce	! mov.l @(r0,r12),r3
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x025a	! sts fpul,r2
	.short	0x6473	! mov r7,r4
	.short	0x6593	! mov r9,r5
	.short	0x0297	! mul.l r9,r2
	.short	0x6273	! mov r7,r2
	.short	0x011a	! sts macl,r1
	.short	0x3218	! sub r1,r2
	.short	0x430b	! jsr @r3
	.short	0x0009	! nop
	.short	0x075a	! sts fpul,r7
	.short	0x4228	! shll16 r2
	.short	0x618d	! extu.w r8,r1
	.short	0x221b	! or r1,r2
	.short	0x07d7	! mul.l r13,r7
	.short	0x031a	! sts macl,r3
	.short	0x3232	! cmp/hs r3,r2
	.short	0x8907	! bt 0xc2e0
	.short	0x32bc	! add r11,r2
	.short	0x32b2	! cmp/hs r11,r2
	.short	0x77ff	! add #-1,r7
	.short	0x8b03	! bf 0xc2e0
	.short	0x3232	! cmp/hs r3,r2
	.short	0x8901	! bt 0xc2e0
	.short	0x77ff	! add #-1,r7
	.short	0x32bc	! add r11,r2
	.short	0x6163	! mov r6,r1
	.short	0x4128	! shll16 r1
	.short	0x217b	! or r7,r1
	.short	0x6823	! mov r2,r8
	.short	0x3838	! sub r3,r8
	.short	0x1e13	! mov.l r1,@(12,r14)
	.short	0xae3b	! bra 0xbf66
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x3a62	! cmp/hs r6,r10
	.short	0x8901	! bt 0xc308
	.short	0x77ff	! add #-1,r7
	.short	0x3a9c	! add r9,r10
	.short	0xaf1e	! bra 0xc148
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x77ff	! add #-1,r7
	.short	0x32bc	! add r11,r2
	.short	0xae61	! bra 0xbfea
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x76ff	! add #-1,r6
	.short	0x37bc	! add r11,r7
	.short	0xad5e	! bra 0xbe04
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x0009	! nop
	.short	0x76ff	! add #-1,r6
	.short	0x37bc	! add r11,r7
	.short	0xae1f	! bra 0xbfa6
	.short	0x0009	! nop
	.long	__udivsi3_i4@GOT
	.size	__udivmoddi4,.-__udivmoddi4
	.section	.rodata
	.align 2
	.global	__clz_tab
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

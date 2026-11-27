	.file	"divdi.c"
	.stabs	"/home/pspbuild/psp/TC630SP2_897_libgcc/cvs/tools/gcc/nto-x86-o-ntosh/gcc/",100,0,0,.LLtext0
	.stabs	"../../gcc/config/sh/divdi.c",100,0,0,.LLtext0
	.text
.LLtext0:
	.stabs	"gcc2_compiled.",60,0,0,0
	.stabs	"int:t(0,1)=r(0,1);0020000000000;0017777777777;",128,0,0,0
	.stabs	"char:t(0,2)=r(0,2);0;127;",128,0,0,0
	.stabs	"long int:t(0,3)=r(0,1);0020000000000;0017777777777;",128,0,0,0
	.stabs	"unsigned int:t(0,4)=r(0,1);0000000000000;0037777777777;",128,0,0,0
	.stabs	"long unsigned int:t(0,5)=r(0,1);0000000000000;0037777777777;",128,0,0,0
	.stabs	"long long int:t(0,6)=r(0,1);01000000000000000000000;0777777777777777777777;",128,0,0,0
	.stabs	"long long unsigned int:t(0,7)=r(0,1);0000000000000;01777777777777777777777;",128,0,0,0
	.stabs	"short int:t(0,8)=r(0,8);-32768;32767;",128,0,0,0
	.stabs	"short unsigned int:t(0,9)=r(0,9);0;65535;",128,0,0,0
	.stabs	"signed char:t(0,10)=r(0,10);-128;127;",128,0,0,0
	.stabs	"unsigned char:t(0,11)=r(0,11);0;255;",128,0,0,0
	.stabs	"float:t(0,12)=r(0,1);4;0;",128,0,0,0
	.stabs	"double:t(0,13)=r(0,1);8;0;",128,0,0,0
	.stabs	"long double:t(0,14)=r(0,1);8;0;",128,0,0,0
	.stabs	"complex int:t(0,15)=s8real:(0,1),0,32;imag:(0,1),32,32;;",128,0,0,0
	.stabs	"complex float:t(0,16)=r(0,16);4;0;",128,0,0,0
	.stabs	"complex double:t(0,17)=r(0,17);8;0;",128,0,0,0
	.stabs	"complex long double:t(0,18)=r(0,18);8;0;",128,0,0,0
	.stabs	"void:t(0,19)=(0,19)",128,0,0,0
	.stabs	"DItype:t(0,20)=(0,6)",128,0,1,0
	.stabs	"UDItype:t(0,21)=(0,7)",128,0,2,0
	.stabs	"SItype:t(0,22)=(0,3)",128,0,3,0
	.stabs	"USItype:t(0,23)=(0,5)",128,0,4,0
	.stabs	"word_type:t(0,24)=(0,3)",128,0,5,0
	.stabs	"UQItype:t(0,25)=(0,11)",128,0,6,0
	.stabs	"DIstruct:T(0,26)=s8low:(0,22),0,32;high:(0,22),32,32;;",128,0,0,0
	.stabs	"DIstruct:t(0,27)=(0,26)",128,0,15,0
	.stabs	"DIunion:t(0,28)=(0,29)=u8s:(0,27),0,64;ll:(0,20),0,64;;",128,0,17,0
	.align 5
	.global	__divdi3_i4
	.type	__divdi3_i4,@function
__divdi3_i4:
	.stabs	"__divdi3_i4:F(0,20)",36,0,21,134514080
	.stabs	"u:P(0,20)",64,0,20,4
	.stabs	"v:P(0,20)",64,0,20,6
	mov.l	r8,@-r15
	cmp/pz	r5
	mov.l	r9,@-r15
	mov.l	r10,@-r15
	mov.l	r14,@-r15
	mov	#0,r10
	sts.l	pr,@-r15
	mov	r15,r14
	bt	.L1
	clrt
	mov	#-1,r10
	negc	r4,r1
	negc	r5,r2
	mov	r1,r4
	mov	r2,r5
.L1:
	cmp/pz	r7
	bt	.L2
	clrt
	not	r10,r10
	negc	r6,r8
	negc	r7,r9
	mov	r8,r6
	mov	r9,r7
.L2:
	add	#-4,r15
	mov	#0,r1
	mov.l	r1,@r15
	mov.l	.L3,r1
	jsr	@r1
	nop
	tst	r10,r10
	bt	.L4
	clrt
	negc	r0,r0
	negc	r1,r1
.L4:
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	mov.l	@r15+,r8
	rts
	nop
.L3:
	.long	__udivmoddi4
.LLscope0:
	.size	__divdi3_i4,.LLscope0-__divdi3_i4
	.stabs	"",36,0,0,.LLscope0-__divdi3_i4
	.align 5
	.global	__udivdi3_i4
	.type	__udivdi3_i4,@function
__udivdi3_i4:
	.stabs	"__udivdi3_i4:F(0,21)",36,0,45,134514176
	.stabs	"n:P(0,21)",64,0,44,4
	.stabs	"d:P(0,21)",64,0,44,6
	mov.l	r14,@-r15
	mov	#0,r1
	sts.l	pr,@-r15
	mov	r15,r14
	add	#-4,r15
	mov.l	r1,@r15
	mov.l	.L5,r1
	jsr	@r1
	nop
	mov	r1,r2
	mov	r0,r1
	mov	r2,r1
	mov	r14,r15
	lds.l	@r15+,pr
	mov.l	@r15+,r14
	rts
	nop
	nop
.L5:
	.long	__udivmoddi4
.LLscope1:
	.size	__udivdi3_i4,.LLscope1-__udivdi3_i4
	.stabs	"",36,0,0,.LLscope1-__udivdi3_i4
	.text
	.stabs	"",100,0,0,Letext
Letext:
	.ident	"GCC: (GNU) 2.95.3"

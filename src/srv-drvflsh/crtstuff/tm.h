#define OBJECT_FORMAT_ELF
#define INIT_SECTION_ASM_OP "\t.section\t.init"
#define FINI_SECTION_ASM_OP "\t.section\t.fini"
#define TEXT_SECTION_ASM_OP "\t.text"
#define JCR_SECTION_NAME ".jcr"
#define TARGET_ATTRIBUTE_WEAK __attribute__ ((weak))
#define USER_LABEL_PREFIX ""
#define CRT_CALL_STATIC_FUNCTION(SECTION_OP, FUNC) \
   asm (SECTION_OP "\n\
	mov.l	1f,r1\n\
	mova	2f,r0\n\
	braf	r1\n\
	lds	r0,pr\n\
0:	.p2align 2\n\
1:	.long	" USER_LABEL_PREFIX #FUNC " - 0b\n\
2:\n" TEXT_SECTION_ASM_OP);

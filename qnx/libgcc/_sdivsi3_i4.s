	.file	"libgcc1.S"
	.global	__sdivsi3_i4
__sdivsi3_i4:
	lds	r4,fpul
	float	fpul,dr0
	lds	r5,fpul
	float	fpul,dr2
	fdiv	dr2,dr0
	rts
	ftrc	dr0,fpul

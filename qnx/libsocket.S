	.text
	.irp	f,socket,connect
	.global	\f
	.type	\f,@function
\f:	rts
	nop
	.endr

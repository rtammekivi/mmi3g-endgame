	.text
	.irp	f,_init_libc,exit,open,read,write,lseek,close,printf,strlen,memcmp,memcpy,strtoul,atexit,devctl,rename,sleep,ftruncate
	.global	\f
	.type	\f,@function
\f:	rts
	nop
	.endr

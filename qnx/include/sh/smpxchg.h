


















#ifndef __SMPXCHG_H_INCLUDED
#define __SMPXCHG_H_INCLUDED


#include <sh/cpu.h>
#include <sh/inline.h>

#ifndef	__KERCPU_H_



static __inline__ unsigned __attribute__((__unused__))
_smp_cmpxchg(volatile unsigned *__dst, unsigned __cmp, unsigned __src) {
	unsigned	__res;
		__asm__ __volatile__(
		"	mov		%2,r0;"
		"	mov		%3,r5;"
		"	mov		%1,r4;"
		"	trapa	#0xff;"
		"	mov		r0,%0;"
		: "=&r" (__res)
		: "r" (__dst), "r" (__cmp), "r" (__src)
		: "r0", "r4", "r5","cc","memory"
		);
	return(__res);
}

static __inline__ unsigned __attribute__((__unused__))
_smp_xchg(volatile unsigned *__dst, unsigned __new) {
	unsigned	__res;
		__asm__ __volatile__(
		"	mov.l	@%1,r0;"
		"	mov		%1,r4;"
		"1:;"
		"	mov		%2,r5;"
		"	trapa	#0xff;"
		"	bf		1b;"
		"	mov		r0,%0;"
		: "=&r" (__res)
		: "r" (__dst), "r" (__new)
		: "r0", "r4", "r5","cc","memory"
		);
	return(__res);
}





static __inline__ unsigned __attribute__((__unused__))
_mux_smp_cmpxchg(volatile unsigned *__dst, unsigned __cmp, unsigned __src) {
	unsigned	__res;

		__asm__ __volatile__(
		"mova	1f,r0;"
 		".balignw 4, 0x9;"
		"mov	#2f-1f,r1;"
		"add	#-1,r15;"
		"1:;"
		"mov.l	@%1,%0;"
		"cmp/eq	%0,%2;"
		"bf	2f;"
		"mov.l	%3,@%1;"
		"2:;"
		"add 	#1,r15;"
		: "=&r" (__res)
		: "r" (__dst), "r" (__cmp), "r" (__src)
		: "r0", "r1", "cc", "memory"
		);
	return(__res);
}

static __inline__ unsigned __attribute__((__unused__))
_mux_smp_xchg(volatile unsigned *__dst, unsigned __new) {
	unsigned	__res;

		__asm__ __volatile__(
		"mova	1f,r0;"
 		".balignw 4, 0x9;"
		"mov	#2f-1f,r1;"
		"add	#-1,r15;"
		"1:;"
		"mov.l 	@%1,%0;"
		"mov.l	%2,@%1;"
		"2:;"
		"add 	#1,r15;"
		: "=&r" (__res)
		: "r" (__dst), "r" (__new)
		: "r0", "r1", "memory"
		);
	return(__res);
}

#define _mutex_smp_cmpxchg(d, c, s)	_mux_smp_cmpxchg((d), (c), (s))
#define _mutex_smp_xchg(d, n)		_mux_smp_xchg((d), (n))

#endif
#endif






















#ifndef __NEUTRINO_H_INCLUDED
#error sh/neutrino.h should not be included directly.
#endif

__BEGIN_DECLS

#ifndef	__KERCPU_H_
#include <sh/cpu.h>
extern volatile unsigned long	*__shadow_imask;
static __inline__ void __attribute__((__unused__))
(__inline_InterruptEnable)(void) {
	unsigned	__tmp;

	__tmp = *__shadow_imask | ~SH_SR_IMASK;

	__asm__ __volatile__(
		"stc	sr,r0;"
		"and	%0,r0;"
		"ldc	r0,sr;"
		 :
		 : "r"(__tmp)
		 : "r0"
	);
}

static __inline__ void __attribute__((__unused__))
(__inline_InterruptDisable)(void) {

	__asm__ __volatile__(
		"stc	sr,r0;"
		"or		#0xf0,r0;"
		"ldc	r0,sr;"
		:
		:
		: "r0"
	);
}

static __inline__ void __attribute__((__unused__))
(__inline_InterruptUnlock)(struct intrspin *__spin) {
	__spin->value = 0;
	__inline_InterruptEnable();
}
#endif

static __inline__ void __attribute__((__unused__))
(__inline_InterruptLock)(struct intrspin *__spin) {

	__inline_InterruptDisable();

	__spin->value = 1;
}

static __inline__ unsigned
(__inline_InterruptStatus)(void) {
	unsigned __val;
	__asm__ __volatile__( "stc sr,%0" : "=&r" (__val));
	return (__val & 0xf0) ^ 0xf0;
}

static __inline__ void __attribute__((__unused__))
(__inline_DebugBreak)(void) {
	__asm__ __volatile__( "trapa	#0xfd" );
}

static __inline__ void __attribute__((__unused__))
(__inline_DebugKDBreak)(void) {
	__asm__ __volatile__( ".word	0xfffd" );
}


static __inline__ void __attribute__((__unused__))
(__inline_DebugKDOutput)(const char *__text, _CSTD size_t __len) {
	__asm__ __volatile__(
		"mov		%0,r4;"
		"mov 		%1,r5;"
		"trapa		#0xfc"
		:
		: "r" (__text), "r" (__len)
		: "r4", "r5"
	);
}

#define CLOCKCYCLES_INCR_BIT	32

#ifndef __KERCPU_H_

#define __SH_VM_TIMERPAGE_ADDR	0x7bff8000
#define __SH_MMR_TMU_TOCR		0xffd80000
#define __SH_MMR_TMU_TCOR1		0xffd80014
#define __SH_MMR_TMU_TCNT1		0xffd80018

#if defined(SH_VM_TIMERPAGE_ADDR) && (__SH_VM_TIMERPAGE_ADDR != SH_VM_TIMERPAGE_ADDR)
    #error "SH_VM_TIMERPAGE_ADDR != __SH_VM_TIMERPAGE_ADDR"
#endif

static __inline__ _Uint64t __attribute__((__unused__))
ClockCycles(void) {
	unsigned __lo, __tmp;
	unsigned __addr1, __addr2;

	__addr1 = __SH_VM_TIMERPAGE_ADDR+(__SH_MMR_TMU_TCOR1-__SH_MMR_TMU_TOCR);
	__addr2 = __SH_VM_TIMERPAGE_ADDR+(__SH_MMR_TMU_TCNT1-__SH_MMR_TMU_TOCR);

	__asm__ __volatile__(
		"mov.l	@%2,%0;"
		"mov.l	@%3,%1;"
		"sub	%1,%0;"
		: "=&r" (__lo), "=&r" (__tmp)
		: "r" (__addr1), "r" (__addr2)
	);
	return (_Uint64t) __lo << CLOCKCYCLES_INCR_BIT;
}
#endif

__END_DECLS





















#ifndef _SETJMP_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define _SETJMP_H_INCLUDED
#endif

#ifndef _SETJMP_H_DECLARED
#define _SETJMP_H_DECLARED

#include <_pack64.h>

__BEGIN_DECLS

_C_STD_BEGIN
typedef struct _jmp_buf {
	union {
		unsigned int 	__savearea[__JMPBUFSIZE];
		__jmpbufalign	__alignment;
	}				__jmpbuf_un;
	int				__flg;
	long			__msk[2];
} jmp_buf[1];
_C_STD_END

extern int  _setjmp(_CSTD jmp_buf __env);
extern void _longjmp(_CSTD jmp_buf __env, int __val) __attribute__((__noreturn__));

extern void longjmp(_CSTD jmp_buf __env, int __val) __attribute__((__noreturn__));
#if defined(__EXT_POSIX1_200112)





extern int  setjmp(_CSTD jmp_buf);
extern int  sigsetjmp(_CSTD jmp_buf __env, int __msk);
#endif

typedef _CSTD jmp_buf		sigjmp_buf;
extern void __sigjmp_prolog(sigjmp_buf __env, int __msk);
extern void siglongjmp(sigjmp_buf __env, int __val) __attribute__((__noreturn__));

#define sigsetjmp(__env, __msk)	(__sigjmp_prolog((__env), (__msk)), _setjmp(__env))
#define setjmp(__env)			sigsetjmp(__env, 1)
#define longjmp(__env, __val)	siglongjmp((__env), (__val))

#if defined(__X86__)
 #if defined(__WATCOMC__)
   #pragma aux _setjmp modify [8087];
 #endif
#elif defined(__PPC__) \
   || defined(__MIPS__) \
   || defined(__SH__) \
   || defined(__ARM__)
#else
 #error not configured for system
#endif

#include <_packpop.h>

__END_DECLS

#endif

#ifdef _STD_USING
using std::jmp_buf;
#endif

#endif



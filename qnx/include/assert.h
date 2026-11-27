


















#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

_C_STD_BEGIN

#undef assert

#ifdef NDEBUG
 #define assert(__ignore) ((void)0)
#else
__BEGIN_DECLS
extern void __assert(const char *__expr, const char *__file, unsigned __line, const char *__func);
__END_DECLS
#ifdef __func
#define assert(__expr)   ((__expr)?(void)0: _CSTD __assert(#__expr,__FILE__,__LINE__,__func))
#else
#define assert(__expr)   ((__expr)?(void)0: _CSTD __assert(#__expr,__FILE__,__LINE__,0))
#endif
#endif

_C_STD_END





















#ifndef _UTIME_H_INCLUDED
#define _UTIME_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

_C_STD_BEGIN

#if defined(__TIME_T)
typedef __TIME_T	time_t;
#undef __TIME_T
#endif

_C_STD_END

#include <_pack64.h>

struct utimbuf {
    time_t      actime;
    time_t      modtime;
};

__BEGIN_DECLS




#if defined(__EXT_QNX)
extern int futime( int __fildes, const struct utimbuf * __times );
#endif
extern int utime( const char *__path, const struct utimbuf * __times );

#include <_packpop.h>

__END_DECLS

#endif



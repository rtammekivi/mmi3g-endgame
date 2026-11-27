

















#ifndef _LIBGEN_H_INCLUDED
#define _LIBGEN_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

__BEGIN_DECLS

#if defined(__EXT_POSIX2)
extern char     *basename( char * __fname );
extern char     *dirname( char * __fname );
#endif

#if defined(__EXT_QNX)
_C_STD_BEGIN
#if defined(__SIZE_T)
typedef __SIZE_T	size_t;
#undef __SIZE_T
#endif
_C_STD_END
extern char *pathfind_r(__const char *__path, __const char *__name, __const char *__mode, char *__buff, _CSTD size_t __buff_size);
#endif

#if defined(__EXT_UNIX_MISC)
extern int  eaccess(__const char *__path, int __mode);
extern char *pathfind(__const char *__path, __const char *__name, __const char *__mode);
#endif

__END_DECLS

#endif



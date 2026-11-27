


















#ifndef _FNMATCH_H_INCLUDED
#define _FNMATCH_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif


#define FNM_PATHNAME 001
#define FNM_PERIOD   002
#define FNM_NOESCAPE 004
#if defined(__EXT_QNX)
#define FNM_QUOTE    FNM_NOESCAPE
#endif

#define FNM_NOMATCH  1


__BEGIN_DECLS
extern int fnmatch(const char *__expr, const char *__str, int __flags);
__END_DECLS
#endif



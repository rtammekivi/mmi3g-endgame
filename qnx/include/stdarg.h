


















#ifndef _STDARG_H_INCLUDED
#define _STDARG_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

typedef	__va_list			va_list;
#define va_start(__p1,__p2)	__va_start_stdarg(__p1,__p2)
#define va_arg(__p1,__p2)	__va_arg(__p1,__p2)
#define va_end(__p1)		__va_end(__p1)
#define va_copy(__d,__s)	__va_copy(__d,__s)

#endif



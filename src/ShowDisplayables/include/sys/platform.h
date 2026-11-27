#ifndef __PLATFORM_H_INCLUDED
#define __PLATFORM_H_INCLUDED

#include <sys/compiler_gnu.h>
#include <sys/target_nto.h>

typedef unsigned _Uint32t;
typedef int _Int32t;
typedef short _Int16t;
typedef unsigned short _Uint16t;
typedef signed char _Int8t;
typedef unsigned char _Uint8t;
typedef void *_Uintptrt;
typedef double _Float64t;
typedef char _Char;
typedef char _Chars[1];

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif

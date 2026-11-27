

















#ifndef PARAM_H_INCLUDED
#define PARAM_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

__BEGIN_DECLS

#include <time.h>
#include <limits.h>

#define HZ				CLK_TCK

#define MAXHOSTNAMELEN	256

#ifndef MAXPATHLEN
#ifdef PATH_MAX
#define MAXPATHLEN		PATH_MAX
#else
#define MAXPATHLEN		_POSIX_PATH_MAX
#endif
#endif

#ifndef MAXSYMLINKS
#ifdef SYMLOOP_MAX
#define MAXSYMLINKS		SYMLOOP_MAX
#else
#define MAXSYMLINKS		_POSIX_SYMLOOP_MAX
#endif
#endif

#define NBBY			CHAR_BIT

#ifndef NCARGS
#ifdef ARG_MAX
#define	NCARGS			ARG_MAX
#else
#define NCARGS			_POSIX_ARG_MAX
#endif
#endif

#define LITTLE_ENDIAN 1234
#define BIG_ENDIAN    4321

#if defined(__BIGENDIAN__)
#define BYTE_ORDER BIG_ENDIAN
#else
#define BYTE_ORDER LITTLE_ENDIAN
#endif

__END_DECLS

#endif



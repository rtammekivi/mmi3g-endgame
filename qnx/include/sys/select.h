


















#ifndef __SELECT_H_INCLUDED
#define __SELECT_H_INCLUDED

#ifndef _LIMITS_H_INCLUDED
#include <limits.h>
#endif

#ifndef _SYS_TIME_H_
#include <sys/time.h>
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef FD_SETSIZE
 #define FD_SETSIZE 256
#endif

typedef struct fd_set {
    int fds_bits[(FD_SETSIZE + sizeof(int) * CHAR_BIT - 1) / (sizeof(int) * CHAR_BIT)];
} fd_set;

#define FD_SET(fd, p)   ((p)->fds_bits[(fd)/(sizeof(int)*CHAR_BIT)] |= \
                (1 << ((fd) % ((sizeof(int))*CHAR_BIT))))

#define FD_CLR(fd, p)   ((p)->fds_bits[(fd)/(sizeof(int)*CHAR_BIT)] &= \
                ~(1 << ((fd) % (sizeof(int)*CHAR_BIT))))

#define FD_ISSET(fd, p) ((p)->fds_bits[(fd)/(sizeof(int)*CHAR_BIT)] & \
                (1 << ((fd) % (sizeof(int)*CHAR_BIT))))

#define FD_ZERO(p)  _CSTD memset((p), 0, sizeof *(p))


__BEGIN_DECLS
struct timeval;
extern int select(int __nfds, fd_set *__readfds, fd_set *__writefds, fd_set *__errorfds, struct timeval *__timeout);

#if defined(__EXT_QNX)
struct sigevent;
struct timespec;
union sigval;
extern int _select_event(int __maxfd, fd_set *__readfds, fd_set *__writefds,
			fd_set *__exceptfds, const struct timespec *__ts,
			struct sigevent *__event, int (*eventwait)(const struct timespec *__ts,
			union sigval *__value, void *__arg), void *__arg);
extern int _select_block(const struct timespec *__ts, union sigval *__value, void *__arg);
#endif

#ifndef __MEMSET_DEFINED
#define __MEMSET_DEFINED

_C_STD_BEGIN
#if defined(__SIZE_T)
typedef __SIZE_T	size_t;
#undef __SIZE_T
#endif

extern void *memset( void *__s, int __c, size_t __n );
_C_STD_END

#endif

__END_DECLS

#endif



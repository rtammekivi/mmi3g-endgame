

















#ifndef __UIO_H_INCLUDED
#define __UIO_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#include <_pack64.h>

_C_STD_BEGIN

#if defined(__SSIZE_T)
typedef __SSIZE_T	ssize_t;
#undef __SSIZE_T
#endif

#if defined(__SIZE_T)
typedef __SIZE_T	size_t;
#undef __SIZE_T
#endif

_C_STD_END

#if defined(__EXT_UNIX_MISC)
#define UIO_MAXIOV   1024
#define UIO_SMALLIOV    8
#endif

#if defined(__IOVEC_T)
typedef __IOVEC_T	iov_t;
#undef __IOVEC_T
#endif

#include <_packpop.h>

__BEGIN_DECLS

extern _CSTD ssize_t readv(int __fildes, const struct iovec *__iov, int __nparts);
extern _CSTD ssize_t writev(int __fildes, const struct iovec *__iov, int __nparts);

#if defined(__EXT_QNX)
extern _CSTD ssize_t  _readxv(int __fd, struct iovec *__iovec, int __nparts, unsigned __xtype, void *__xdata, _CSTD size_t __xdatalen, _CSTD size_t __nbytes);
extern _CSTD ssize_t  _writexv(int __fd, struct iovec *__iovec, int __nparts, unsigned __xtype, void *__xdata, _CSTD size_t __xdatalen, _CSTD size_t __nbytes);
#endif

__END_DECLS

#endif



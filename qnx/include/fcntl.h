


















#ifndef _FCNTL_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define _FCNTL_H_INCLUDED
#endif

#ifndef _FCNTL_H_DECLARED
#define _FCNTL_H_DECLARED

#ifndef _UNISTD_H_INCLUDED
#include <unistd.h>
#endif

#ifndef __STAT_H_INCLUDED
#include <sys/stat.h>
#endif

_C_STD_BEGIN

#if defined(__MODE_T)
typedef __MODE_T	mode_t;
#undef __MODE_T
#endif

_C_STD_END

#if defined(__OFF_T)
typedef __OFF_T		off_t;
#undef __OFF_T
#endif

#if defined(__OFF64_T)
typedef __OFF64_T	off64_t;
#undef __OFF64_T
#endif

#if defined(__PID_T)
typedef __PID_T		pid_t;
#undef __PID_T
#endif










#define O_RDONLY    000000
#define O_WRONLY    000001
#define O_RDWR      000002





#define O_ACCMODE   000003





#define O_NONBLOCK  000200
#define O_APPEND    000010

#ifndef O_NDELAY
#define O_NDELAY O_NONBLOCK
#endif

#if defined(_QNX_SOURCE) || (_POSIX_C_SOURCE+0 >= 199309) || (!defined(NO_EXT_KEYS) && !defined(_POSIX_C_SOURCE))
#define O_DSYNC     000020
#define O_RSYNC     000100
#define O_SYNC      000040
#endif





#define O_CREAT     000400
#define O_TRUNC     001000
#define O_EXCL      002000
#define O_NOCTTY    004000

#if defined(_QNX_SOURCE) || (!defined(NO_EXT_KEYS) && !defined(_POSIX_C_SOURCE))
#define O_TEXT      000000
#define O_BINARY    000000
#define O_CLOEXEC   020000
#define O_REALIDS   040000
#define O_LARGEFILE 0100000
#define O_ASYNC     0200000




#define O_SETFLAG   (O_NONBLOCK|O_APPEND|O_DSYNC|O_RSYNC|O_SYNC|O_LARGEFILE)
#endif





#define F_DUPFD     0
#define F_GETFD     1
#define F_SETFD     2
#define F_GETFL     3
#define F_SETFL     4

#if _FILE_OFFSET_BITS - 0 == 64
#define F_SETLK     106
#define F_SETLKW    107
#define F_ALLOCSP   110
#define F_FREESP    111
#define F_GETLK     114
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
#define F_SETLK     6
#define F_SETLKW    7
#define F_ALLOCSP   10
#define F_FREESP    11
#define F_GETLK     14
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif

#if _LARGEFILE64_SOURCE - 0 > 0
#define F_SETLK64   106
#define F_SETLKW64  107
#define F_ALLOCSP64 110
#define F_FREESP64  111
#define F_GETLK64   114
#endif

#define F_CHKFL     8
#define F_ISSTREAM  13
#define F_PRIV      15
#define F_NPRIV     16
#define F_QUOTACTL  17
#define F_BLOCKS    18
#define F_BLKSIZE   19

#define F_RSETLK    20
#define F_RGETLK    21
#define F_RSETLKW   22

#define F_GETOWN    35
#define F_SETOWN    36





#define FD_CLOEXEC  0x01





#define F_RDLCK     1
#define F_WRLCK     2
#define F_UNLCK     3




#define   LOCK_SH   0x1
#define   LOCK_EX   0x2
#define   LOCK_NB   0x4
#define   LOCK_UN   0x8

#if defined(__EXT_POSIX1_200112)
#define POSIX_FADV_NORMAL		0
#define POSIX_FADV_SEQUENTIAL	1
#define POSIX_FADV_RANDOM		2
#define POSIX_FADV_WILLNEED		3
#define POSIX_FADV_DONTNEED		4
#define POSIX_FADV_NOREUSE		5
#endif

#include <_pack64.h>





typedef struct flock {
    _Int16t     l_type;
    _Int16t     l_whence;
    _Int32t     zero1;
#if _FILE_OFFSET_BITS - 0 == 64
	off_t		l_start;
	off_t		l_len;
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
#if defined(__LITTLEENDIAN__)
	off_t		l_start;
	off_t		l_start_hi;
	off_t		l_len;
	off_t		l_len_hi;
#elif defined(__BIGENDIAN__)
	off_t		l_start_hi;
	off_t		l_start;
	off_t		l_len_hi;
	off_t		l_len;
#else
 #error endian not configured for system
#endif
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
    pid_t       l_pid;
    _Uint32t	l_sysid;
} flock_t;

#if _LARGEFILE64_SOURCE - 0 > 0
typedef struct flock64 {
    _Int16t     l_type;
    _Int16t     l_whence;
    _Int32t     zero1;
    off64_t     l_start;
    off64_t     l_len;
    pid_t       l_pid;
    _Uint32t	l_sysid;
} flock64_t;
#endif

#include <_packpop.h>

__BEGIN_DECLS





#if _LARGEFILE64_SOURCE - 0 > 0
extern int open64(const char *__path, int __oflag, ...);
extern int creat64(const char *__path, _CSTD mode_t __mode);
#endif

#if defined(__EXT_POSIX1_198808)
extern int open(const char *__path, int __oflag, ...);
extern int creat(const char *__path, _CSTD mode_t __mode);
extern int fcntl(int __fildes, int __cmd, ...);
#endif

#if _FILE_OFFSET_BITS - 0 == 64
#if defined(__GNUC__)
extern int open(const char *, int, ...) __asm__("open64");
extern int creat(const char *, _CSTD mode_t) __asm__("creat64");
#elif defined(__WATCOMC__)
#pragma aux open "open64";
#pragma aux creat "creat64";
#elif defined(_PRAGMA_REDEFINE_EXTNAME)
#pragma redefine_extname open open64
#pragma redefine_extname creat creat64
#else
#define open open64
#define creat creat64
#endif
#endif

extern int flock(int __fd, int __operation);

#if defined(__EXT_POSIX1_200112)
#if _LARGEFILE64_SOURCE - 0 > 0 || _FILE_OFFSET_BITS - 0 == 64
extern int posix_fadvise64(int __fd, off64_t __offset, size_t __len, int __advice);
extern int posix_fallocate64(int __fd, off64_t __offset, size_t __len);
#endif

#if _FILE_OFFSET_BITS-0 == 64
#if defined(__WATCOMC__)
extern int posix_fadvise(int __fd, off_t __offset, size_t __len, int __advice);
#pragma aux posix_fadvise "posix_fadvise64";
extern int posix_fallocate(int __fd, off_t __offset, size_t __len);
#pragma aux posix_fallocate "posix_fallocate64";
#else
static __inline int __attribute__((__unused__)) posix_fadvise(int __fd, off_t __offset, size_t __len, int __advice) {
	return posix_fadvise64(__fd, __offset, __len, __advice);
}
static __inline int __attribute__((__unused__)) posix_fallocate(int __fd, off_t __offset, size_t __len) {
	return posix_fallocate64(__fd, __offset, __len);
}
#endif
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
extern int posix_fadvise(int __fd, off_t __offset, size_t __len, int __advice);
extern int posix_fallocate(int __fd, off_t __offset, size_t __len);
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif

#endif

#if defined(__EXT_PCDOS)
extern int _vopen(const char *__path, int __oflag, int __sflag, __va_list __ap);
extern int sopen( const char *__path, int __oflag, int __share, ... );
#endif

#if defined(__EXT_QNX)
struct _io_connect_entry;

extern int _connect_entry(int __base, const char *__path, mode_t __mode, unsigned __oflag, unsigned __sflag, unsigned __subtype, int __testcancel, unsigned __access, unsigned __file_type, unsigned __extra_type, unsigned __extra_len, const void *__extra, unsigned __response_len, void *__response, int *__status, struct _io_connect_entry *__entry, int __enoretry);

extern int _connect_fd(int __base, const char *__path, mode_t __mode, unsigned __oflag, unsigned __sflag, unsigned __subtype, int __testcancel, unsigned __access, unsigned __file_type, unsigned __extra_type, unsigned __extra_len, const void *__extra, unsigned __response_len, void *__response, int *__status, int *fd_len, void *fd_array);

extern int _connect(int __base, const char *__path, mode_t __mode, unsigned __oflag, unsigned __sflag, unsigned __subtype, int __testcancel, unsigned __access, unsigned __file_type, unsigned __extra_type, unsigned __extra_len, const void *__extra, unsigned __response_len, void *__response, int *__status);

extern int _connect_combine(const char *__path, mode_t __mode, unsigned __oflag, unsigned __sflag, int __testcancel, unsigned __file_type, unsigned __extra_len, void *__extra, unsigned __response_len, void *__response);

extern int _connect_object(const char *__name, const char *__prefix, mode_t __mode, int __oflag, unsigned __file_type, unsigned __extra_type, unsigned __extra_len, const void *__extra);

extern int _unlink_object(const char *__name, const char *__prefix, unsigned __file_type);
#endif

__END_DECLS

#endif

#ifdef _STD_USING
using std::mode_t;
#endif

#endif





















#ifndef __STAT_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define __STAT_H_INCLUDED
#endif

#ifndef __STAT_H_DECLARED
#define __STAT_H_DECLARED

_C_STD_BEGIN

#if defined(__MODE_T)
typedef __MODE_T	mode_t;
#undef __MODE_T
#endif

#if defined(__DEV_T)
typedef __DEV_T		dev_t;
#undef __DEV_T
#endif

#if defined(__TIME_T)
typedef __TIME_T	time_t;
#undef __TIME_T
#endif

_C_STD_END

#if defined(__NLINK_T)
typedef __NLINK_T	nlink_t;
#undef __NLINK_T
#endif

#if defined(__OFF_T)
typedef __OFF_T		off_t;
#undef __OFF_T
#endif

#if defined(__OFF64_T)
typedef __OFF64_T	off64_t;
#undef __OFF64_T
#endif

#if defined(__INO_T)
typedef __INO_T		ino_t;
#undef __INO_T
#endif

#if defined(__INO64_T)
typedef __INO64_T	ino64_t;
#undef __INO64_T
#endif

#if defined(__UID_T)
typedef __UID_T		uid_t;
#undef __UID_T
#endif

#if defined(__GID_T)
typedef __GID_T		gid_t;
#undef __GID_T
#endif

#if defined(__BLKSIZE_T)
typedef __BLKSIZE_T			blksize_t;
#undef __BLKSIZE_T
#endif

#if defined(__BLKCNT64_T)
typedef __BLKCNT64_T		blkcnt64_t;
#undef __BLKCNT64_T
#endif

#if defined(__FSBLKCNT64_T)
typedef __FSBLKCNT64_T		fsblkcnt64_t;
#undef __FSBLKCNT64_T
#endif

#if defined(__FSFILCNT64_T)
typedef __FSFILCNT64_T		fsfilcnt64_t;
#undef __FSFILCNT64_T
#endif

#if defined(__BLKCNT_T)
typedef __BLKCNT_T			blkcnt_t;
#undef __BLKCNT_T
#endif

#if defined(__FSBLKCNT_T)
typedef __FSBLKCNT_T		fsblkcnt_t;
#undef __FSBLKCNT_T
#endif

#if defined(__FSFILCNT_T)
typedef __FSFILCNT_T		fsfilcnt_t;
#undef __FSFILCNT_T
#endif

#if defined(__EXT_QNX)
#if defined(__PID_T)
typedef __PID_T		pid_t;
#undef __PID_T
#endif
#endif

#include <_pack64.h>

struct stat {
#if _FILE_OFFSET_BITS - 0 == 64
	ino_t			st_ino;
	off_t			st_size;
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
#if defined(__LITTLEENDIAN__)
	ino_t			st_ino;
	ino_t			st_ino_hi;
	off_t			st_size;
	off_t			st_size_hi;
#elif defined(__BIGENDIAN__)
	ino_t			st_ino_hi;
	ino_t			st_ino;
	off_t			st_size_hi;
	off_t			st_size;
#else
 #error endian not configured for system
#endif
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
	_CSTD dev_t		st_dev;
	_CSTD dev_t		st_rdev;
	uid_t			st_uid;
	gid_t			st_gid;
	_CSTD time_t	st_mtime;
	_CSTD time_t	st_atime;
	_CSTD time_t	st_ctime;
	_CSTD mode_t	st_mode;
	nlink_t			st_nlink;
	blksize_t		st_blocksize;
	_Int32t			st_nblocks;
	blksize_t		st_blksize;
#if _FILE_OFFSET_BITS - 0 == 64
	blkcnt_t		st_blocks;
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
#if defined(__LITTLEENDIAN__)
	blkcnt_t		st_blocks;
	blkcnt_t		st_blocks_hi;
#elif defined(__BIGENDIAN__)
	blkcnt_t		st_blocks_hi;
	blkcnt_t		st_blocks;
#else
 #error endian not configured for system
#endif
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
};

#if _LARGEFILE64_SOURCE - 0 > 0
struct stat64 {
	ino64_t			st_ino;
	off64_t			st_size;
	_CSTD dev_t		st_dev;
	_CSTD dev_t		st_rdev;
	uid_t			st_uid;
	gid_t			st_gid;
	_CSTD time_t	st_mtime;
	_CSTD time_t	st_atime;
	_CSTD time_t	st_ctime;
	_CSTD mode_t	st_mode;
	nlink_t			st_nlink;
	blksize_t		st_blocksize;
	_Int32t			st_nblocks;
	blksize_t		st_blksize;
	blkcnt64_t		st_blocks;
};
#endif

#define _S_IFMT     0xF000
#define _S_IFIFO    0x1000
#define _S_IFCHR    0x2000
#define _S_IFDIR    0x4000
#define _S_IFNAM    0x5000
#define _S_IFBLK    0x6000
#define _S_IFREG    0x8000
#define _S_IFLNK    0xA000
#define _S_IFSOCK   0xC000

#define S_ISFIFO(m) (((m)&_S_IFMT)==_S_IFIFO)
#define S_ISCHR(m)  (((m)&_S_IFMT)==_S_IFCHR)
#define S_ISDIR(m)  (((m)&_S_IFMT)==_S_IFDIR)
#define S_ISBLK(m)  (((m)&_S_IFMT)==_S_IFBLK)
#define S_ISREG(m)  (((m)&_S_IFMT)==_S_IFREG)

#define S_ISLNK(m)  (((m)&_S_IFMT)==_S_IFLNK)
#define S_ISNAM(m)  (((m)&_S_IFMT)==_S_IFNAM)
#define S_ISSOCK(m) (((m)&_S_IFMT)==_S_IFSOCK)


#define S_TYPEISMQ(buf)     (S_ISNAM((buf)->st_mode)&&((buf)->st_rdev==_S_INMQ))
#define S_TYPEISSEM(buf)    (S_ISNAM((buf)->st_mode)&&((buf)->st_rdev==_S_INSEM))
#define S_TYPEISSHM(buf)    (S_ISNAM((buf)->st_mode)&&((buf)->st_rdev==_S_INSHD))
#define S_TYPEISTMO(buf)    (S_ISNAM((buf)->st_mode)&&((buf)->st_rdev==_S_INTMO))






#define _S_INSEM        00001
#define _S_INSHD        00002
#define _S_INMQ         00003
#define _S_INTMO        00004
#define _S_QNX_SPECIAL  040000

#if defined(_POSIX_SOURCE) || !defined(NO_EXT_KEYS)




#define S_IFMT      _S_IFMT
#define S_IFIFO     _S_IFIFO
#define S_IFCHR     _S_IFCHR
#define S_IFDIR     _S_IFDIR
#define S_IFNAM     _S_IFNAM
#define S_IFBLK     _S_IFBLK
#define S_IFREG     _S_IFREG
#define S_IFLNK     _S_IFLNK
#define S_IFSOCK    _S_IFSOCK

#define S_INSEM     _S_INSEM
#define S_INSHD     _S_INSHD
#define S_INMQ      _S_INMQ

#define S_IPERMS    000777
#endif

#define S_ISUID     004000
#define S_ISGID     002000
#define S_ISVTX     001000
#define S_ENFMT     002000




#define S_IRWXU     000700
#define S_IRUSR     000400
#define S_IWUSR     000200
#define S_IXUSR     000100
#define S_IREAD     S_IRUSR
#define S_IWRITE    S_IWUSR
#define S_IEXEC     S_IXUSR




#define S_IRWXG     000070
#define S_IRGRP     000040
#define S_IWGRP     000020
#define S_IXGRP     000010




#define S_IRWXO     000007
#define S_IROTH     000004
#define S_IWOTH     000002
#define S_IXOTH     000001

__BEGIN_DECLS




#if _LARGEFILE64_SOURCE - 0 > 0
extern int stat64(const char *__path, struct stat64 *__buf);
extern int lstat64(const char *__path, struct stat64 *__buf);
extern int fstat64(int __fildes, struct stat64 *__buf);
#endif

#if defined(__EXT_POSIX1_198808)
extern int stat(const char *__path, struct stat *__buf);
extern int lstat(const char *__path, struct stat *__buf);
extern int fstat(int __fildes, struct stat *__buf);
#endif

#if _FILE_OFFSET_BITS - 0 == 64
#if defined(__GNUC__)
extern int stat(const char *, struct stat *) __asm__("stat64");
extern int lstat(const char *, struct stat *) __asm__("lstat64");
extern int fstat(int, struct stat *) __asm__("fstat64");
#elif defined(__WATCOMC__)
#pragma aux stat "stat64";
#pragma aux lstat "lstat64";
#pragma aux fstat "fstat64";
#elif defined(_PRAGMA_REDEFINE_EXTNAME)
#pragma redefine_extname stat stat64
#pragma redefine_extname lstat lstat64
#pragma redefine_extname fstat fstat64
#else
#define stat stat64
#define lstat lstat64
#define fstat fstat64
#endif
#endif

extern int chmod(const char *__path, _CSTD mode_t __mode);
extern int fchmod(int __fildes, _CSTD mode_t __mode);
extern int isfdtype(int __fildes, int __fdtype);
extern int mkdir(const char *__path, _CSTD mode_t __mode);
extern int mkfifo(const char *__path, _CSTD mode_t __mode);
extern int mknod(const char *__path, _CSTD mode_t __mode, _CSTD dev_t __dev);
extern int _mknod_extra(const char *__path, _CSTD mode_t __mode, _CSTD dev_t __dev,
            unsigned __extra_type, unsigned __extra_len, void *__extra);
extern _CSTD mode_t umask(_CSTD mode_t __cmask);

#if defined(__EXT_QNX)
extern _CSTD mode_t _umask(pid_t __pid, _CSTD mode_t __cmask);
#endif

#include <_packpop.h>

__END_DECLS

#endif

#ifdef _STD_USING
using std::mode_t; using std::dev_t; using std::time_t;
#endif

#endif



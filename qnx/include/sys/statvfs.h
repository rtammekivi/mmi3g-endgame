


















#ifndef __STATVFS_H_INCLUDED
#define __STATVFS_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#include <_pack64.h>

#if defined(__FSBLKCNT64_T)
typedef __FSBLKCNT64_T		fsblkcnt64_t;
#undef __FSBLKCNT64_T
#endif

#if defined(__FSFILCNT64_T)
typedef __FSFILCNT64_T		fsfilcnt64_t;
#undef __FSFILCNT64_T
#endif

#if defined(__FSBLKCNT_T)
typedef __FSBLKCNT_T		fsblkcnt_t;
#undef __FSBLKCNT_T
#endif

#if defined(__FSFILCNT_T)
typedef __FSFILCNT_T		fsfilcnt_t;
#undef __FSFILCNT_T
#endif

struct statvfs {
	unsigned long	f_bsize;
	unsigned long	f_frsize;
#if _FILE_OFFSET_BITS - 0 == 64
	fsblkcnt_t		f_blocks;
	fsblkcnt_t		f_bfree;
	fsblkcnt_t		f_bavail;
	fsfilcnt_t		f_files;
	fsfilcnt_t		f_ffree;
	fsfilcnt_t		f_favail;
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
#if defined(__LITTLEENDIAN__)
	fsblkcnt_t		f_blocks;
	fsblkcnt_t		f_blocks_hi;
	fsblkcnt_t		f_bfree;
	fsblkcnt_t		f_bfree_hi;
	fsblkcnt_t		f_bavail;
	fsblkcnt_t		f_bavail_hi;
	fsfilcnt_t		f_files;
	fsfilcnt_t		f_files_hi;
	fsfilcnt_t		f_ffree;
	fsfilcnt_t		f_ffree_hi;
	fsfilcnt_t		f_favail;
	fsfilcnt_t		f_favail_hi;
#elif defined(__BIGENDIAN__)
	fsblkcnt_t		f_blocks_hi;
	fsblkcnt_t		f_blocks;
	fsblkcnt_t		f_bfree_hi;
	fsblkcnt_t		f_bfree;
	fsblkcnt_t		f_bavail_hi;
	fsblkcnt_t		f_bavail;
	fsfilcnt_t		f_files_hi;
	fsfilcnt_t		f_files;
	fsfilcnt_t		f_ffree_hi;
	fsfilcnt_t		f_ffree;
	fsfilcnt_t		f_favail_hi;
	fsfilcnt_t		f_favail;
#else
 #error endian not configured for system
#endif
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
	unsigned long	f_fsid;
	char			f_basetype[16];
	unsigned long	f_flag;
	unsigned long	f_namemax;
	unsigned long	f_filler[21];
};

#if _LARGEFILE64_SOURCE - 0 > 0
struct statvfs64 {
	unsigned long	f_bsize;
	unsigned long	f_frsize;
	fsblkcnt64_t	f_blocks;
	fsblkcnt64_t	f_bfree;
	fsblkcnt64_t	f_bavail;
	fsfilcnt64_t	f_files;
	fsfilcnt64_t	f_ffree;
	fsfilcnt64_t	f_favail;
	unsigned long	f_fsid;
	char			f_basetype[16];
	unsigned long	f_flag;
	unsigned long	f_namemax;
	unsigned long	f_filler[21];
};
#endif

#include <_packpop.h>

#define ST_RDONLY        0x01
#define ST_NOEXEC        0x02
#define ST_NOSUID        0x04
#define ST_NOCREAT       0x08
#define ST_OFF32         0x10
#define ST_NOATIME       0x20

__BEGIN_DECLS

#if _LARGEFILE64_SOURCE - 0 > 0
extern int statvfs64(const char *__path, struct statvfs64 *__buf);
extern int fstatvfs64(int __fildes, struct statvfs64 *__buf);
#endif

#if defined(__EXT_XOPEN_EX)
extern int statvfs(const char *__path, struct statvfs *__buf);
extern int fstatvfs(int __fildes, struct statvfs *__buf);
#endif

#if _FILE_OFFSET_BITS - 0 == 64
#if defined(__GNUC__)
extern int statvfs(const char *, struct statvfs *) __asm__("statvfs64");
extern int fstatvfs(int, struct statvfs *) __asm__("fstatvfs64");
#elif defined(__WATCOMC__)
#pragma aux statvfs "statvfs64";
#pragma aux fstatvfs "fstatvfs64";
#elif defined(_PRAGMA_REDEFINE_EXTNAME)
#pragma redefine_extname statvfs statvfs64
#pragma redefine_extname fstatvfs fstatvfs64
#else
#define statvfs statvfs64
#define fstatvfs fstatvfs64
#endif
#endif

__END_DECLS

#endif



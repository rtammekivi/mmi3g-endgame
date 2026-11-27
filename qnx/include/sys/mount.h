

















#ifndef __MOUNT_H_INCLUDED
#define __MOUNT_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef __STATVFS_H_INCLUDED
 #include <sys/statvfs.h>
#endif


#define _MOUNT_READONLY	ST_RDONLY
#define _MOUNT_NOEXEC	ST_NOEXEC
#define _MOUNT_NOSUID	ST_NOSUID
#define _MOUNT_NOCREAT	ST_NOCREAT
#define _MOUNT_OFF32	ST_OFF32
#define _MOUNT_NOATIME	ST_NOATIME


#define _MOUNT_BEFORE   0x00010000
#define _MOUNT_AFTER    0x00020000
#define _MOUNT_OPAQUE   0x00040000


#define _MOUNT_UNMOUNT  0x00001000
#define _MOUNT_REMOUNT  0x00002000
#define _MOUNT_FORCE	0x00004000
#define _MOUNT_ENUMERATE	0x00008000
#define _MOUNT_IMPLIED	0x00080000


#define _MFLAG_OCB      0x80000000
#define _MFLAG_SPEC     0x40000000
#define _MFLAG_STRUCT   0x20000000

__BEGIN_DECLS








int mount(const char *spec, const char *dir, int flags,
          const char *type, const void *data, int datalen);




int umount(const char *dir, int flags);

__END_DECLS




#define _MOPTION_RDONLY		"ro"
#define _MOPTION_RDWR		"rw"
#define _MOPTION_EXEC		"exec"
#define _MOPTION_NOEXEC		"noexec"
#define _MOPTION_SUID		"suid"
#define _MOPTION_NOSUID		"nosuid"
#define _MOPTION_ATIME		"atime"
#define _MOPTION_NOATIME	"noatime"
#define _MOPTION_REMOUNT	"remount"
#define _MOPTION_ENUMERATE	"enumerate"
#define _MOPTION_BEFORE		"before"
#define _MOPTION_AFTER		"after"
#define _MOPTION_OPAQUE		"opaque"
#define _MOPTION_NOSTAT		"nostat"
char * mount_parse_generic_args(char *options, int *flags);





#define NFS_FS_TYPE				"nfs"
#define CIFS_FS_TYPE			"cifs"
#define QNX4_FS_TYPE			"qnx4"
#define EXT2_FS_TYPE			"ext2"
#define DOS_FS_TYPE				"dos"
#define CD_FS_TYPE				"cd"
#define FLASH_FS_TYPE			"flash"

#endif



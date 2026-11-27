


















#ifndef _DEVCTL_H_INCLUDED
#define _DEVCTL_H_INCLUDED


#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __TYPES_H_INCLUDED
 #include <sys/types.h>
#endif

#ifndef _LIMITS_H_INCLUDED
 #include <limits.h>
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif








#define _POSIX_DEVDIR_NONE		0
#define _POSIX_DEVDIR_TO		0x80000000
#define _POSIX_DEVDIR_FROM		0x40000000
#define _POSIX_DEVDIR_TOFROM	(_POSIX_DEVDIR_TO | _POSIX_DEVDIR_FROM)
#define _POSIX_DEVDIR_CMD_MASK	0x0000FFFF

#define DEVDIR_NONE				_POSIX_DEVDIR_NONE
#define DEVDIR_TO				_POSIX_DEVDIR_TO
#define DEVDIR_FROM				_POSIX_DEVDIR_FROM
#define DEVDIR_TOFROM			_POSIX_DEVDIR_TOFROM
#define DEVDIR_CMD_MASK			_POSIX_DEVDIR_CMD_MASK

__BEGIN_DECLS


struct iovec;
extern int devctl(int fd, int dcmd, void *dev_data_ptr, _CSTD size_t nbytes, int *dev_info_ptr);
extern int devctlv(int fd, int dcmd, int sparts, int rparts, const struct iovec *sv, const struct iovec *rv, int *dev_info_ptr);
extern int get_device_command(int command);
extern int get_device_direction(int command);
extern int set_device_direction(int command, int direction);

#define get_device_command(_cmd)			((_cmd)&DEVDIR_CMD_MASK)
#define get_device_direction(_cmd)			((_cmd)&DEVDIR_TOFROM)
#define set_device_direction(_cmd, _dir)	((_cmd)|(_dir))


































#define _DCMD_ALL		0x01
#define _DCMD_FSYS		0x02
#define _DCMD_BLK		_DCMD_FSYS
#define _DCMD_CHR		0x03
#define _DCMD_NET		0x04
#define _DCMD_MISC		0x05
#define _DCMD_IP		0x06
#define _DCMD_MIXER		0x07
#define _DCMD_PROC		0x08
#define _DCMD_MEM		0x09
#define _DCMD_INPUT		0x0A
#define _DCMD_PHOTON	0x0B
#define _DCMD_CAM		0x0C
#define _DCMD_USB		0x0D
#define _DCMD_MEDIA     0x0E
#define _DCMD_CAM_SIM	0x0F

#define __DIOF(class, cmd, data)	((sizeof(data)<<16) + ((class)<<8) + (cmd) + _POSIX_DEVDIR_FROM)
#define __DIOT(class, cmd, data)	((sizeof(data)<<16) + ((class)<<8) + (cmd) + _POSIX_DEVDIR_TO)
#define __DIOTF(class, cmd, data)	((sizeof(data)<<16) + ((class)<<8) + (cmd) + _POSIX_DEVDIR_TOFROM)

#define __DION(class, cmd)			(((class)<<8) + (cmd) + _POSIX_DEVDIR_NONE)
#define _DEVCTL_DATA(msg)			((void *)(sizeof(msg) + (char *)(&msg)))

#if defined(__EXT_QNX)
#define _DEVCTL_FLAG_NORETVAL	0x00000001
#define _DEVCTL_FLAG_NOTTY		0x00000002
#define _DEVCTL_FLAG_NOCANCEL	0x00000004

extern int _devctl(int fd, int dcmd, void *data_ptr, _CSTD size_t nbytes, unsigned flags);
#endif

__END_DECLS

#endif



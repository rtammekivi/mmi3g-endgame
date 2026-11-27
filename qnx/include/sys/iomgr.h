

















#ifndef __IOMGR_H_INCLUDED
#define __IOMGR_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

enum _mgr_types {
	_IOMGR_FSYS = 0x02,
	_IOMGR_TCPIP = 0x06,
	_IOMGR_PHOTON = 0x0B,
	_IOMGR_CAM = 0x0C,
	_IOMGR_PCI = 0x0d,
	_IOMGR_NETMGR = 0x0e,
	_IOMGR_REGISTRY = 0x10,
	_IOMGR_PCCARD = 0x11,
	_IOMGR_USB = 0x12,
	_IOMGR_MEDIA = 0x13,
	_IOMGR_PMM = 0x14,
	_IOMGR_DISPLAY = 0x15,
	_IOMGR_PRIVATE_BASE = 0xf000,
	_IOMGR_PRIVATE_MAX = 0xffff
};


#define _NOTIFY_COND_EXTEN		0x80000000


#define _NOTIFY_COND_OBAND		0x40000000
#define _NOTIFY_COND_OUTPUT		0x20000000
#define _NOTIFY_COND_INPUT		0x10000000












#define _NOTIFY_COND_MASK		0xf0000000
#define _NOTIFY_DATA_MASK		(~_NOTIFY_COND_MASK)



#define _NOTIFY_CONDE_RDNORM	0x00000001
#define _NOTIFY_CONDE_WRNORM	0x00000002
#define _NOTIFY_CONDE_RDBAND	0x00000004
#define _NOTIFY_CONDE_PRI		0x00000008
#define _NOTIFY_CONDE_WRBAND	0x00000010
#define _NOTIFY_CONDE_ERR		0x00000020
#define _NOTIFY_CONDE_HUP		0x00000040

#define _NOTIFY_CONDE_NVAL		0x00001000








#define _NOTIFY_MAXCOND 15


#define _NOTIFY_FLAGS_EXTEN_FIRST			0x00000001





















#define _NOTIFY_ACTION_TRANARM	0x0
#define _NOTIFY_ACTION_CONDARM	0x1
#define _NOTIFY_ACTION_POLL		0x2
#define _NOTIFY_ACTION_POLLARM	0x3
#define _NOTIFY_ACTION_MASK		0x3




#define _FDINFO_FLAG_LOCALPATH	0x00000001




#define _FDINFO_LOCKS			0x00000001
#define _FDINFO_MMAPS			0x00000002

struct _fdinfo {
	_Uint32t					mode;
	_Uint32t					ioflag;
	_Uint64t					offset;
	_Uint64t					size;
	_Uint32t					flags;
	_Uint16t					sflag;
	_Uint16t					count;
	_Uint16t					rcount;
	_Uint16t					wcount;
	_Uint16t					rlocks;
	_Uint16t					wlocks;
	_Uint32t					zero[6];
};

__BEGIN_DECLS
#if 0
extern int readcond(int __fd, void *__buff, int __nbytes, int __min, int __time, int __timeout);
extern int ionotify(int __fd, int __action, int __flags, const struct sigevent *__event);
#endif
extern int iofdinfo(int __fd, unsigned __flags, struct _fdinfo *__info, char *__path, int __maxlen);
__END_DECLS

#endif



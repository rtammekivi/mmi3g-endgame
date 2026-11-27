

















#ifndef __IOMSG_H_INCLUDED
#define __IOMSG_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef _STDINT_H_INCLUDED
#include <stdint.h>
#endif

#ifndef __TYPES_H_INCLUDED
 #include <sys/types.h>
#endif

#ifndef __STAT_H_INCLUDED
 #include <sys/stat.h>
#endif

#ifndef __STATVFS_H_INCLUDED
 #include <sys/statvfs.h>
#endif

#ifndef __NEUTRINO_H_INCLUDED
 #include <sys/neutrino.h>
#endif

#ifndef _UTIME_H_INCLUDED
 #include <utime.h>
#endif

#ifndef __FTYPE_H_INCLUDED
 #include <sys/ftype.h>
#endif

#ifndef _LIMITS_H_INCLUDED
 #include <limits.h>
#endif

#ifndef __MOUNT_H_INCLUDED
 #include <sys/mount.h>
#endif

#ifndef __IOMGR_H_INCLUDED
 #include <sys/iomgr.h>
#endif

#ifndef	__PM_H_INCLUDED
 #include <sys/pm.h>
#endif

__BEGIN_DECLS

#include <_pack64.h>




enum _msg_bases {
	_IO_BASE = 0x100,
	_IO_MAX = 0x1FF
};

enum _io__Uint16types {
	_IO_CONNECT = _IO_BASE,
	_IO_READ,
	_IO_WRITE,
	_IO_RSVD_CLOSE_OCB,
	_IO_STAT,
	_IO_NOTIFY,
	_IO_DEVCTL,
	_IO_RSVD_UNBLOCK,
	_IO_PATHCONF,
	_IO_LSEEK,
	_IO_CHMOD,
	_IO_CHOWN,
	_IO_UTIME,
	_IO_OPENFD,
	_IO_FDINFO,
	_IO_LOCK,
	_IO_SPACE,
	_IO_SHUTDOWN,
	_IO_MMAP,
	_IO_MSG,
	_IO_RSVD,
	_IO_DUP,
	_IO_CLOSE,
	_IO_RSVD_LOCK_OCB,
	_IO_RSVD_UNLOCK_OCB,
	_IO_SYNC,
	_IO_POWER
};


enum _io_msg_xtypes {
	_IO_XTYPE_NONE,
	_IO_XTYPE_READCOND,
	_IO_XTYPE_MQUEUE,
	_IO_XTYPE_TCPIP,
	_IO_XTYPE_TCPIP_MSG,
	_IO_XTYPE_OFFSET,
	_IO_XTYPE_REGISTRY,
	_IO_XTYPE_MASK =			0x000000ff,










	_IO_XFLAG_DIR_EXTRA_HINT =	0x00000100,

	_IO_XFLAG_NONBLOCK =		0x00004000,
	_IO_XFLAG_BLOCK =			0x00008000

};

struct _xtype_readcond {
	_Int32t			min;
	_Int32t			time;
	_Int32t			timeout;
};

struct _xtype_offset {
	off64_t		offset;
};








struct _io_connect {
	_Uint16t				type;
	_Uint16t				subtype;
	_Uint32t				file_type;
	_Uint16t				reply_max;
	_Uint16t				entry_max;
	_Uint32t				key;
	_Uint32t				handle;
	_Uint32t				ioflag;
	_Uint32t				mode;
	_Uint16t				sflag;
	_Uint16t				access;
	_Uint16t				zero;
	_Uint16t				path_len;
	_Uint8t					eflag;
	_Uint8t					extra_type;
	_Uint16t				extra_len;
	char					path[1];
};


enum _io_connect_subtypes {
	_IO_CONNECT_COMBINE,
	_IO_CONNECT_COMBINE_CLOSE,
	_IO_CONNECT_OPEN,
	_IO_CONNECT_UNLINK,
	_IO_CONNECT_RENAME,
	_IO_CONNECT_MKNOD,
	_IO_CONNECT_READLINK,
	_IO_CONNECT_LINK,
	_IO_CONNECT_RSVD_UNBLOCK,
	_IO_CONNECT_MOUNT
};


enum _io_connect_extra_type {
	_IO_CONNECT_EXTRA_NONE,
	_IO_CONNECT_EXTRA_LINK,
	_IO_CONNECT_EXTRA_SYMLINK,
	_IO_CONNECT_EXTRA_MQUEUE,
	_IO_CONNECT_EXTRA_PHOTON,
	_IO_CONNECT_EXTRA_SOCKET,
	_IO_CONNECT_EXTRA_SEM,
	_IO_CONNECT_EXTRA_RESMGR_LINK,
	_IO_CONNECT_EXTRA_PROC_SYMLINK,
	_IO_CONNECT_EXTRA_RENAME,
	_IO_CONNECT_EXTRA_MOUNT,
	_IO_CONNECT_EXTRA_MOUNT_OCB,
	_IO_CONNECT_EXTRA_TYMEM
};


#define _IO_FLAG_RD					0x00000001
#define _IO_FLAG_WR					0x00000002
#define _IO_FLAG_MASK				0x00000003


#define _IO_CONNECT_EFLAG_DIR		0x01
#define _IO_CONNECT_EFLAG_DOT		0x02






#define _IO_CONNECT_RET_UMASK		0x00020000
#define _IO_CONNECT_RET_NOCTTY		0x00040000
#define _IO_CONNECT_RET_CHROOT		0x00080000
#define _IO_CONNECT_RET_MSG			0x00100000

#define _IO_CONNECT_RET_TYPE_MASK	0x0001e000
#define _IO_CONNECT_RET_FTYPE		0x00008000
#define _IO_CONNECT_RET_LINK		0x00010000

#define _IO_CONNECT_RET_FLAG		0x80000000

#define _IO_SET_CONNECT_RET(_c, _s)	_RESMGR_STATUS(_c, _IO_CONNECT_RET_FLAG | (_s))


struct _io_connect_link_reply {
	_Uint32t					reserved1;
    _Uint32t                    file_type;
	_Uint8t						eflag;
	_Uint8t						reserved2[1];
	_Uint16t					chroot_len;
	_Uint32t					umask;
	_Uint16t					nentries;
	_Uint16t					path_len;







};


struct _io_connect_ftype_reply {
        _Uint16t                                        status;
        _Uint16t                                        reserved;
        _Uint32t                                        file_type;
};


struct _io_connect_entry {
	_Uint32t						nd;
	_Int32t							pid;
	_Int32t							chid;
	_Uint32t						handle;
	_Uint32t						key;
	_Uint32t						file_type;
	_Uint16t						prefix_len;
	_Uint16t						zero[3];
};

typedef union {
	struct _io_connect					connect;
	struct _io_connect_link_reply		link_reply;
	struct _io_connect_ftype_reply		ftype_reply;
} io_open_t;


typedef union {
	struct _io_connect					connect;
	struct _io_connect_link_reply		link_reply;
	struct _io_connect_ftype_reply		ftype_reply;
} io_unlink_t;


typedef union {
	struct _io_connect					connect;
	struct _io_connect_link_reply		link_reply;
	struct _io_connect_ftype_reply		ftype_reply;
} io_rename_t;

typedef union _io_rename_extra {
	char								path[1];
} io_rename_extra_t;


typedef union {
	struct _io_connect					connect;
	struct _io_connect_link_reply		link_reply;
	struct _io_connect_ftype_reply		ftype_reply;
} io_mknod_t;


typedef union {
	struct _io_connect					connect;
	struct _io_connect_link_reply		link_reply;
	struct _io_connect_ftype_reply		ftype_reply;
} io_readlink_t;


typedef union {
	struct _io_connect					connect;
	struct _io_connect_link_reply		link_reply;
	struct _io_connect_ftype_reply		ftype_reply;
} io_link_t;

struct _io_resmgr_link_extra {
	_Uint32t							nd;
	_Int32t								pid;
	_Int32t								chid;
	_Uint32t							handle;
	_Uint32t							flags;
	_Uint32t							file_type;
	_Uint32t							reserved[2];
};

typedef union _io_link_extra {
	struct _msg_info					info;
	void								*ocb;
	char								path[1];
	struct _io_resmgr_link_extra		resmgr;
} io_link_extra_t;

typedef union {
	struct _io_connect					connect;
	struct _io_connect_link_reply		link_reply;
	struct _io_connect_ftype_reply		ftype_reply;
} io_mount_t;

typedef struct _io_mount_extra {
	_Uint32t			flags;
	_Uint32t			nbytes;
	_Uint32t			datalen;
	_Uint32t			zero[1];
	union {
		struct {
			struct _msg_info	info;
		}					cl;
		struct {
			void				*ocb;
			void				*data;
			char				*type;
			char				*special;
			void				*zero[4];
		}					srv;
	}					extra;
} io_mount_extra_t;









struct _io_combine {
	_Uint16t					type;
	_Uint16t					combine_len;
};

#define _IO_COMBINE_FLAG		0x8000





struct _io_close {
	_Uint16t					type;
	_Uint16t					combine_len;
};

typedef union {
	struct _io_close			i;
} io_close_t;




struct _io_write {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Int32t						nbytes;
	_Uint32t					xtype;
	_Uint32t					zero;

};


typedef union {
	struct _io_write			i;

} io_write_t;

#define _IO_SET_WRITE_NBYTES(_c, _s)	_RESMGR_STATUS(_c, _s)




struct _io_read {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Int32t						nbytes;
	_Uint32t					xtype;
	_Uint32t					zero;
};

typedef union {
	struct _io_read				i;


} io_read_t;

#define _IO_SET_READ_NBYTES(_c, _s)	_RESMGR_STATUS(_c, _s)




struct _io_stat {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint32t					zero;
};

typedef union {
	struct _io_stat				i;
	struct stat					o;
} io_stat_t;





struct _io_notify {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Int32t						action;
	_Int32t						flags;
	struct sigevent				event;


	_Int32t						mgr[2];
	_Int32t						flags_extra_mask;
	_Int32t						flags_exten;
	_Int32t						nfds;
	_Int32t						fd_first;
	_Int32t						nfds_ready;
	_Int64t						timo;

};

struct _io_notify_reply {
	_Uint32t					zero;
	_Uint32t					flags;


	_Int32t						flags2;
	struct sigevent				event;
	_Int32t						mgr[2];
	_Int32t						flags_extra_mask;
	_Int32t						flags_exten;
	_Int32t						nfds;
	_Int32t						fd_first;
	_Int32t						nfds_ready;
	_Int64t						timo;

};

typedef union {
	struct _io_notify			i;
	struct _io_notify_reply		o;
} io_notify_t;





struct _io_devctl {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Int32t						dcmd;
	_Int32t						nbytes;
	_Int32t						zero;

};

struct _io_devctl_reply {
	_Uint32t					zero;
	_Int32t						ret_val;
	_Int32t						nbytes;
	_Int32t						zero2;

    } ;

typedef union {
	struct _io_devctl			i;
	struct _io_devctl_reply		o;
} io_devctl_t;





struct _io_pathconf {
	_Uint16t					type;
	_Uint16t					combine_len;
	short						name;
	_Uint16t					zero;
};

typedef union {
	struct _io_pathconf			i;

} io_pathconf_t;

#define _IO_SET_PATHCONF_VALUE(_c, _s)	_RESMGR_STATUS(_c, _s)





struct _io_lseek {
	_Uint16t					type;
	_Uint16t					combine_len;
	short						whence;
	_Uint16t					zero;
	_Uint64t					offset;
};

typedef union {
	struct _io_lseek			i;
	_Uint64t					o;
} io_lseek_t;





struct _io_chmod {
	_Uint16t					type;
	_Uint16t					combine_len;
	mode_t						mode;
};

typedef union {
	struct _io_chmod			i;
} io_chmod_t;





struct _io_chown {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Int32t						gid;
	_Int32t						uid;
};

typedef union {
	struct _io_chown			i;
} io_chown_t;





struct _io_utime {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Int32t						cur_flag;
	struct utimbuf				times;
};

typedef union {
	struct _io_utime			i;
} io_utime_t;






enum _io_openfd_xtypes {
	_IO_OPENFD_NONE,
	_IO_OPENFD_PIPE,
	_IO_OPENFD_KQUEUE,
	_IO_OPENFD_ACCEPT,
	_IO_OPENFD_SCTP_PEELOFF
};

struct _io_openfd {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint32t					ioflag;
	_Uint16t					sflag;
	_Uint16t					xtype;
	struct _msg_info			info;
	_Uint32t					reserved2;
	_Uint32t					key;
};

typedef union {
	struct _io_openfd			i;
} io_openfd_t;





struct _io_fdinfo {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint32t					flags;
	_Int32t						path_len;
	_Uint32t					reserved;
};

struct _io_fdinfo_reply {
	_Uint32t					zero[2];
	struct _fdinfo				info;

};

typedef union {
	struct _io_fdinfo			i;
	struct _io_fdinfo_reply		o;
} io_fdinfo_t;

#define _IO_SET_FDINFO_LEN(_c, _s)	_RESMGR_STATUS(_c, _s)




struct _io_lock {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint32t					subtype;
	_Int32t						nbytes;

};

struct _io_lock_reply {
	_Uint32t					zero[3];

};

typedef union {
	struct _io_lock				i;
	struct _io_lock_reply		o;
} io_lock_t;





struct _io_space {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint16t					subtype;
	short						whence;
	_Uint64t					start;
	_Uint64t					len;
};

typedef union {
	struct _io_space			i;
	_Uint64t					o;
} io_space_t;





struct _io_shutdown {
	_Uint16t					type;
	_Uint16t					combine_len;
};

struct _io_shutdown_reply {
	_Uint32t					zero;
};

typedef union {
	struct _io_shutdown			i;
	struct _io_shutdown_reply	o;
} io_shutdown_t;





struct _io_mmap {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint32t					prot;
	_Uint64t					offset;
	struct _msg_info			info;
	_Uint32t					zero[6];
};

struct _io_mmap_reply {
	_Uint32t					zero;
	_Uint32t					flags;
	_Uint64t					offset;
	_Int32t						coid;
	_Int32t						fd;
};

typedef union {
	struct _io_mmap				i;
	struct _io_mmap_reply		o;
} io_mmap_t;





struct _io_dup {
	_Uint16t					type;
	_Uint16t					combine_len;
	struct _msg_info			info;
	_Uint32t					reserved;
	_Uint32t					key;
};

typedef union {
	struct _io_dup				i;
} io_dup_t;





struct _io_msg {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint16t					mgrid;
	_Uint16t					subtype;
};

typedef union {
	struct _io_msg				i;
} io_msg_t;





struct _io_sync {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint32t					flag;
};

typedef union {
	struct _io_sync				i;
} io_sync_t;





struct _io_power {
	_Uint16t					type;
	_Uint16t					combine_len;
	_Uint32t					subtype;
	_Uint32t					flags;
	_Int32t						mode;
};


enum _io_power_subtypes {
	_IO_POWER_GET,
	_IO_POWER_SET,
	_IO_POWER_MODES,
	_IO_POWER_MODEATTR
};

typedef union {
	struct _io_power			i;
	pm_power_attr_t				o;


} io_power_t;

#include <_packpop.h>

__END_DECLS


#endif



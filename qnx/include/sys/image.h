


















#ifndef __IMAGE_H_INCLUDED
#define __IMAGE_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#include _NTO_HDR_(_pack64.h)

enum {
	IMAGE_FLAGS_BIGENDIAN	= 0x01,
	IMAGE_FLAGS_READONLY	= 0x02,
	IMAGE_FLAGS_INO_BITS	= 0x04
};


#define IMAGE_SIGNATURE		"imagefs"
#define IMAGE_SIGNATURE_REV	"sfegami"
struct image_header {
	char				signature[7];
	unsigned char		flags;
	unsigned long		image_size;
	unsigned long		hdr_dir_size;
	unsigned long		dir_offset;
	unsigned long		boot_ino[4];
	unsigned long		script_ino;
	unsigned long		chain_paddr;
	unsigned long		spare[10];
	unsigned long		mountflags;
	char				mountpoint[1];
};

#define IFS_BOOTSTRAP_SIGNATURE (('B'<<24)|('S'<<16)|('H'<<8)|('D'<<0))
struct ifs_bootstrap_head {
	_Uint32t	signature;
	_Uintptrt	bootstrap;
};

struct ifs_bootstrap_data {
	_Uint32t	size;
	_Uintptrt	next_entry;
	_Paddr64t	next_base;
};

#define IFS_INO_PROCESSED_ELF	0x80000000
#define IFS_INO_RUNONCE_ELF		0x40000000
#define IFS_INO_BOOTSTRAP_EXE	0x20000000

union image_dirent {
	struct image_attr {
		unsigned short		size;
		unsigned short		extattr_offset;
		unsigned long		ino;
		unsigned long		mode;
		unsigned long		gid;
		unsigned long		uid;
		unsigned long		mtime;
	}					attr;
	struct image_file {
		struct image_attr	attr;
		unsigned long		offset;
		unsigned long		size;
		char				path[1];
	}					file;
	struct image_dir {
		struct image_attr	attr;
		char				path[1];
	}					dir;
	struct image_symlink {
		struct image_attr	attr;
		unsigned short		sym_offset;
		unsigned short		sym_size;
		char				path[1];

	}					symlink;
	struct image_device {
		struct image_attr	attr;
		unsigned long		dev;
		unsigned long		rdev;
		char				path[1];
	}					device;
};

struct image_trailer {
	unsigned long			cksum;
};


#define SCRIPT_FLAGS_EXTSCHED	0x01
#define SCRIPT_FLAGS_SESSION	0x02
#define SCRIPT_FLAGS_SCHED_SET	0x04
#define SCRIPT_FLAGS_CPU_SET	0x08
#define SCRIPT_FLAGS_BACKGROUND	0x20
#define SCRIPT_FLAGS_KDEBUG		0x40

#define SCRIPT_POLICY_NOCHANGE	0
#define SCRIPT_POLICY_FIFO		1
#define SCRIPT_POLICY_RR		2
#define SCRIPT_POLICY_OTHER		3

#define SCRIPT_TYPE_EXTERNAL	0
#define SCRIPT_TYPE_WAITFOR		1
#define SCRIPT_TYPE_REOPEN		2
#define SCRIPT_TYPE_DISPLAY_MSG	3
#define SCRIPT_TYPE_PROCMGR_SYMLINK	4
#define SCRIPT_TYPE_EXTSCHED_APS	5

#define SCRIPT_CHECKS_MS		100

#define SCRIPT_SCHED_EXT_NONE		0
#define SCRIPT_SCHED_EXT_APS		1

#define SCRIPT_APS_SYSTEM_PARTITION_ID		0
#define SCRIPT_APS_SYSTEM_PARTITION_NAME	"System"
#define SCRIPT_APS_PARTITION_NAME_LENGTH	15
#define SCRIPT_APS_MAX_PARTITIONS			8

union script_cmd {
	struct script_hdr {
		unsigned char	size_lo;
		unsigned char	size_hi;
		unsigned char	type;
		unsigned char	spare;
	} hdr;
	struct script_external {
		struct script_hdr hdr;
		unsigned char	cpu;
		unsigned char	flags;
		union script_external_extsched {
			unsigned char	reserved[2];
			struct {
				unsigned char	id;
				unsigned char	reserved[1];
			}				aps;
		}				extsched;
		unsigned char	policy;
		unsigned char	priority;
		unsigned char	argc;
		unsigned char	envc;
		char			args[1];
	} external;
	struct script_waitfor_reopen {
		struct script_hdr hdr;
		unsigned char	checks_lo;
		unsigned char	checks_hi;
		char			fname[1];
	} waitfor_reopen;
	struct script_display_msg {
		struct script_hdr hdr;
		char			msg[1];
	} display_msg;
	struct script_procmgr_symlink {
		struct script_hdr hdr;
		char			src_dest[1];
	} procmgr_symlink;
	struct script_extsched_aps {
		struct script_hdr	hdr;
		unsigned char		parent;
		unsigned char		budget;
		unsigned char		critical_lo;
		unsigned char		critical_hi;
		unsigned char		id;
		char				pname[1];
	} extsched_aps;
};

#include _NTO_HDR_(_packpop.h)

#endif



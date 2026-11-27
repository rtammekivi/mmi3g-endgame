

















#ifndef __FTYPE_H_INCLUDED
#define __FTYPE_H_INCLUDED

enum _file_type {
	_FTYPE_MATCHED = -1,
	_FTYPE_ALL = -1,
	_FTYPE_ANY = 0,
	_FTYPE_FILE,
	_FTYPE_LINK,
	_FTYPE_SYMLINK,
	_FTYPE_PIPE,
	_FTYPE_SHMEM,
	_FTYPE_MQUEUE,
	_FTYPE_SOCKET,
	_FTYPE_SEM,
	_FTYPE_PHOTON,
	_FTYPE_DUMPER,
	_FTYPE_MOUNT,
	_FTYPE_NAME,
	_FTYPE_TYMEM
};

#define _MAJOR_PATHMGR		"pathmgr"
#define _MAJOR_DEV			"dev"
#define _MAJOR_BLK_PREFIX	"blk-"
#define _MAJOR_CHAR_PREFIX	"char-"
#define _MAJOR_FSYS			"fsys"

#endif



#ifndef HBEXT_H
#define HBEXT_H

#include <inttypes.h>
#include <stdio.h>

struct hbext_dev;
struct hbext_mnt;

struct iofs_size {
	const char				*name;
	int						size;
};

struct iofs_driver;
struct iofs_fsys;

struct iofs_module {
	const char				*name;
	int						version;
	struct iofs_size		*sizes;
	void					*_reserved0;
	void					(*fini)(struct iofs_driver *drv);
	void					*_reserved1[4];
	struct iofs_driver		*driver;
	struct iofs_fsys		*fsys;
	void					*_reserved2[6];
};

struct _dispatch;

struct iofs_ctl {
	char					_pad0[0x18];
	struct _dispatch		*dpp;
	struct iofs_cfg {
		char				_pad0[8];
		unsigned			flags;
	}						*cfg;
	char					_pad1[0x3bc - 0x20];
	int						coid;
};

struct iofs_driver {
	const char				*name;
	void					*_reserved0;
	struct iofs_ctl			*ctl;
	struct iofs_module		*module;
	void					*_reserved1;
	int						devsize;
	int						(*init)();
	void					*_reserved2[3];
	int						(*caps)();
	void					*_reserved3[3];
	int						(*timer)();
	void					(*info)();
	void					*_reserved4;
};

struct hbext_info {
	char					_pad0[0x80];
	char					xml[1];
};

struct hbext_dev {
	char					_pad0[4];
	struct iofs_driver		*driver;
	const char				*proto;
	unsigned				unit;
	const char				*name;
	const char				*type;
	const char				*mount;
	const char				*module;
	unsigned				x20;
	unsigned				x24;
	char					_pad2[0x2c - 0x28];
	unsigned				blksize;
	char					_pad3[0x38 - 0x30];
	unsigned				dflags;
	unsigned				dstatus;
	struct hbext_mnt		*notify;
	int						(*stat)();
	int						(*readlink)();
	int						(*read)();
	int						(*write)();
	int						(*readdir)();
	int						(*op58)();
	int						(*info)(struct hbext_dev *dev, void *xml);
	int						(*notifyfn)();
	int						(*op64)();
	int						(*nfiles)();
	void					(*close)();
	void					(*unmount)(struct hbext_dev *dev);
	unsigned				slot;
	unsigned				status;
	struct hbext_play {
		unsigned			fsm;
		unsigned			track;
		unsigned			pos;
		int					state;
		int					speed;
	}						play;
	char					_pad7[0x10c - 0x90];
	char					mediatype[128];
	int						notified;
	int						isslot;
	char					_pad8[0x198 - 0x194];
	int						mounted;
	int						fd;
	int						fd2;
	char					blkpath[128];
	char					mountpath[128];
	char					devpath[128];
	char					sigpath[128];
	char					_pad10[0x3ac - 0x3a4];
};

struct hbext_mount {
	char					_pad0[0x100];
	struct hbext_dev		*dev;
};

struct hier_node {
	unsigned				_unk00;
	unsigned				w4;
	unsigned				w8;
	unsigned				nlink;
};

struct iofs_dir {
	struct hbext_mnt		*mnt;
	char					_pad0[0x28 - 4];
	int64_t					size;
	char					_pad0b[0x50 - 0x30];
	int						x50;
	char					_pad0c[0x5c - 0x54];
	struct iofs_dir			*parent;
	char					_pad0a[0x64 - 0x60];
	struct hier_node		*node;
	char					_pad1[0x6c - 0x68];
	int						(*strategy)();
	unsigned				attr;
	unsigned				ino;
	int						x78;
};

struct iofs_entry {
	unsigned				ino;
	unsigned				index;
	struct iofs_dir			*dir;
	unsigned				flags;
	char					_pad1[0x14 - 0x10];
	unsigned				mode;
	uint64_t				serial;
	int64_t					size;
	unsigned				x28;
	unsigned				x2c;
	unsigned				blksize;
	unsigned				nlink;
	unsigned				mtime;
	unsigned				atime;
	unsigned				ctime;
	unsigned short			namelen;
	char					name[0x401];
	char					_pad5[0x448 - 0x447];
};

struct iofs_node {
	char					_pad0[0x28];
	int64_t					size;
	char					_pad1[0x70 - 0x30];
	unsigned				ino;
	char					_pad2[0x78 - 0x74];
	int						waiting;
};

struct hbext_mnt {
	char					_pad0[0x20];
	struct hbext_mount		*media;
	const char				*name;
	char					_pad0c[0x40 - 0x28];
	struct hbext_mnt		*notify;
	unsigned				mflags;
	char					_pad0b[0x4c - 0x48];
	unsigned				namemax;
	unsigned				frsize;
	unsigned				inodesize;
	char					_pad0d[0x5c - 0x58];
	unsigned				iosize;
	unsigned				blkshift;
	char					_pad0a[0x78 - 0x64];
	int						active;
	char					_pad1[0x80 - 0x7c];
	char					xml[0x24];
	int						(*op_a4)();
	char					_pad1a[0xb0 - 0xa8];
	int						(*op_b0)();
	int						(*devctl)();
	int						(*op_b8)();
	int						(*op_bc)();
	char					_pad1b[0xc4 - 0xc0];
	int						(*readdir)();
	int						(*stat)();
	char					_pad1c[0xe4 - 0xcc];
	int						(*op_e4)();
	char					_pad1d[0xf0 - 0xe8];
	int						(*readlink)();
	char					_pad1e[0x104 - 0xf4];
	void					(*unmount)(struct hbext_mnt *mnt);
	char					_pad1f[0x10c - 0x108];
	unsigned				*table;
	char					_pad2[0x118 - 0x110];
	unsigned				menuid;
	char					_pad3[0x120 - 0x11c];
	int						shift;
	char					_pad3a[0x190 - 0x124];
	int						devtype;
	unsigned				metastate;
	char					_pad3b[0x3a4 - 0x198];
	unsigned short			metaseq;
	unsigned				curid;
	char					_pad4[0x6cc - 0x3ac];
	unsigned				ctime;
	char					_pad5[0x7ec - 0x6d0];
	unsigned				suboptflags;
};

struct hbext_folder {
	unsigned				id;
	unsigned				x4;
	unsigned				x8;
	char					name[0x268 - 12];
};

struct hbext_state {
	struct hbext_dev		*changer;
	struct hbext_dev		*slot[6];
	struct hbext_mnt		*mnt;
	struct hbext_mnt		*lastmnt;
	int						curslot;
	int						lastslot;
	int						pollmeta;
	char					path[600];
};

struct hbext_devstate {
	unsigned				x0;
	unsigned				nslots;
	unsigned				slotstate[10];
	unsigned				slotid[10];
	unsigned				state;
	unsigned				slottype[10];
};

struct hbext_year {
	unsigned				id;
	char					_pad0[8];
	char					str[44];
};

struct hbext_trackpos {
	unsigned				id;
	unsigned				x4;
};

void fs_log(const char *module, int level, const char *fmt, ...);
void xmlbuf_add(void *xml, const char *tag, const char *value);
void xmlbuf_del(void *xml, const char *tag);
int device_string(struct hbext_dev *dev, char *buf, int size);
int device_init(struct hbext_dev *dev);
int device_nomedia(struct hbext_dev *dev);
struct hbext_dev *device_alloc(struct iofs_driver *driver);
int device_destroy(struct hbext_dev *dev);

#endif

#ifndef MEDIAFS_H
#define MEDIAFS_H

struct iofs_driver;
struct iofs_fsys;
struct mediafs_dev;
struct mediafs_mount;

struct iofs_size {
	const char				*name;
	int						size;
};

struct iofs_module {
	const char				*name;
	int						version;
	const struct iofs_size	*sizes;
	void					*_reserved0[6];
	struct iofs_driver		*driver;
	struct iofs_fsys		*fsys;
	void					*_reserved1[6];
};

struct iofs_driver {
	const char				*name;
	void					*_reserved0[2];
	struct iofs_module		*module;
	void					*_reserved1;
	int						devsize;
	int						(*init)();
	void					*_reserved2[3];
	int						(*caps)();
	void					*_reserved3[3];
	int						(*timer)();
	int						(*info)();
	void					*_reserved4;
};

struct mediafs_dev {
	char					_pad0[4];
	struct iofs_driver		*driver;
	char					_pad1[0x10 - 8];
	const char				*name;
	const char				*type;
	const char				*mount;
	const char				*module;
	char					_pad2[0x2c - 0x20];
	unsigned				blksize;
	char					_pad3[0x38 - 0x30];
	unsigned				dflags;
	char					_pad4[0x5c - 0x3c];
	int						(*caps)();
	char					_pad5[0x68 - 0x60];
	int						(*timer)();
};

struct mediafs_mount {
	char					_pad0[0x80];
	char					xml[0x80];
	struct mediafs_dev		*dev;
};

struct hier_node {
	unsigned				w0;
	unsigned				w4;
	unsigned				w8;
	unsigned				nlink;
};

struct fs_node {
	char					_pad0[8];
	unsigned				owner;
	short					lockcnt;
};

struct fs_attr {
	struct fs_mount			*mnt;
	char					_pad0[0x28 - 4];
	long long				size;
	char					_pad0a[0x50 - 0x30];
	int						x50;
	char					_pad1[0x5c - 0x54];
	struct fs_attr			*parent;
	char					_pad2[0x6c - 0x60];
	int						(*strategy)();
	unsigned				ino;
	unsigned				id;
	int						waiting;
};

struct fs_dir {
	char					_pad0[0x64];
	struct hier_dirnode {
		unsigned			w0;
		unsigned			w4;
		unsigned			w8;
		unsigned			nlink;
	}						*node;
	char					_pad1[0x70 - 0x68];
	unsigned				attr;
};

struct fs_entry {
	unsigned				ino;
	unsigned				index;
	struct fs_attr			*dir;
	unsigned				flags;
	char					_pad1[0x14 - 0x10];
	unsigned				mode;
	unsigned				serial;
	unsigned				x1c;
	long long				size;
	unsigned				x28;
	unsigned				x2c;
	unsigned				blksize;
	unsigned				nlink;
	unsigned				mtime;
	unsigned				atime;
	unsigned				ctime;
	unsigned short			namelen;
	char					name[0x402];
};

struct fs_dirent {
	unsigned				id;
	unsigned				mode;
	const char				*name;
};

struct fs_media {
	char					_pad0[4];
	struct iofs_driver		*driver;
	char					_pad0a[0x40 - 8];
	struct fs_mount			*mount;
	unsigned				dstatus;
	int						(*stat)(struct fs_media *media, unsigned *path, struct fs_entry *ent, int flags);
	int						(*symlink_get)(struct fs_media *media, unsigned *path);
	int						(*read)(struct fs_media *media, unsigned *path, void *data, int len, long long off);
	char					_pad2[0x58 - 0x54];
	int						(*readdir)(struct fs_media *media, unsigned *path, struct fs_dirent *ent, int n,
								int flags);
	int						(*devctl)(struct fs_media *media, unsigned *path, void *msg, int dcmd, void *data,
								int n, int *ret);
	int						(*info)(struct fs_media *media, void *xml);
	int						(*notify)(struct fs_media *media, unsigned *path, int (*fn)(struct fs_attr *a),
								struct fs_attr *a);
	char					_pad3[0x6c - 0x68];
	int						(*nfiles)(struct fs_media *media, unsigned *path);
	void					(*close)(struct fs_media *media, unsigned *path);
	void					(*unmount)(struct fs_media *media);
	char					_pad5[0x7c - 0x78];
	int						(*readnowplaying)(struct fs_media *media, unsigned *path, struct fs_dirent *ent, int n,
								int flags);
};

struct fs_mdev {
	char					_pad0[0x100];
	struct fs_media			*media;
};

struct fs_mount {
	char					_pad0[0x20];
	struct fs_mdev			*mdev;
	const char				*name;
	char					_pad0a[0x34 - 0x28];
	struct fs_node			*node;
	char					_pad0b[0x44 - 0x38];
	unsigned				mflags;
	char					_pad0c[0x4c - 0x48];
	unsigned				namemax;
	unsigned				frsize;
	unsigned				inodesize;
	char					_pad1[0x5c - 0x58];
	unsigned				iosize;
	unsigned				blkshift;
	char					_pad1a[0x80 - 0x64];
	char					xml[0xa4 - 0x80];
	void					(*attr_open)();
	char					_pad1b[0xb0 - 0xa8];
	void					(*attr_close)();
	int						(*devctl)();
	char					_pad1c[0xbc - 0xb8];
	int						(*notify)();
	char					_pad1d[0xc4 - 0xc0];
	int						(*hier_build)();
	int						(*node_get)();
	char					_pad1e[0xe4 - 0xcc];
	int						(*mapfile)();
	char					_pad1f[0xf0 - 0xe8];
	int						(*symlink_get)();
	char					_pad1g[0x104 - 0xf4];
	void					(*unmount)();
	char					_pad1h[0x10c - 0x108];
	unsigned				*table;
	char					_pad2[0x118 - 0x110];
	unsigned				menuid;
	char					_pad3[0x120 - 0x11c];
	int						shift;
	char					_pad4[0x6cc - 0x124];
	unsigned				ctime;
	char					_pad5[0x7fc - 0x6d0];
	void					*events;
	char					evbuf[0x101c];
};

struct hier_node *hier_getdir(struct fs_mount *mnt, int idx, int create);
struct fs_attr *attr_open(struct fs_mount *mnt, struct hier_node *dir, unsigned ino);
void attr_close(struct fs_mount *mnt, struct fs_attr *a, int x, int y);
void mcache_set(struct fs_mount *mnt, unsigned idx, int type, const void *data, int len);
void notify(struct fs_attr *a);
unsigned path_sum(const char *path);
int copyuri(char *dst, int size, const char *src, const char *keep);
int iofsmediabt_fs_node_get(struct fs_mount *mnt, struct fs_entry *ent, unsigned flags, const char *name);
int iofsmediabt_playback_current(struct fs_mount *mnt, char *buf, unsigned size);
int iofsmediabt_current_symlink_get(struct fs_mount *mnt, struct fs_attr *a, char *buf);
void fs_log(const char *name, int level, const char *fmt, ...);
int device_init(struct mediafs_dev *dev);
int device_nomedia(struct mediafs_dev *dev);
struct mediafs_dev *device_alloc(struct iofs_driver *drv, const char *options);
int device_destroy(struct mediafs_dev *dev);
int xmlbuf_add(void *xml, const char *name, const char *value);

#endif

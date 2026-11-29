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
	char					_pad0[0x28];
	long long				size;
	char					_pad0a[0x50 - 0x30];
	int						x50;
	char					_pad1[0x5c - 0x54];
	struct fs_attr			*parent;
	char					_pad2[0x70 - 0x60];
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
	void					*dir;
	unsigned				flags;
	char					_pad1[0x14 - 0x10];
	unsigned				mode;
	char					_pad2[0x20 - 0x18];
	long long				size;
	char					_pad3[0x30 - 0x28];
	unsigned				blksize;
	unsigned				nlink;
	unsigned				mtime;
	unsigned				atime;
	unsigned				ctime;
	char					_pad4[0x46 - 0x44];
	char					name[0x402];
};

struct fs_dirent {
	unsigned				id;
	unsigned				mode;
	const char				*name;
};

struct fs_media {
	char					_pad0[0x4c];
	int						(*symlink_get)(struct fs_media *media, unsigned *path);
};

struct fs_mdev {
	char					_pad0[0x100];
	struct fs_media			*media;
};

struct fs_mount {
	char					_pad0[0x20];
	struct fs_mdev			*mdev;
	char					_pad0a[0x34 - 0x24];
	struct fs_node			*node;
	char					_pad1[0x50 - 0x38];
	unsigned				frsize;
	char					_pad1a[0x10c - 0x54];
	unsigned				*table;
	char					_pad2[0x118 - 0x110];
	unsigned				menuid;
	char					_pad3[0x120 - 0x11c];
	int						shift;
	char					_pad4[0x6cc - 0x124];
	unsigned				ctime;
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

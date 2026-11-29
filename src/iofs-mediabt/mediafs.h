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

void fs_log(const char *name, int level, const char *fmt, ...);
int device_init(struct mediafs_dev *dev);
int device_nomedia(struct mediafs_dev *dev);
struct mediafs_dev *device_alloc(struct iofs_driver *drv, const char *options);
int device_destroy(struct mediafs_dev *dev);
int xmlbuf_add(void *xml, const char *name, const char *value);

#endif

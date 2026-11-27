#ifndef IPOD_H
#define IPOD_H

#include <sys/dispatch.h>

struct iofs_unit {
	char					_pad0[8];
	unsigned				id;
};

struct iofs_globals {
	char					_pad0[0x18];
	dispatch_t				*dpp;
	struct iofs_unit		*unit;
	char					_pad1[0x3bc - 0x20];
	int						coid;
};

struct iofs_driver {
	char					_pad0[8];
	struct iofs_globals		*globals;
	char					_pad1[0x6c - 0xc];
	int						verbose;
};

struct ipod_dev;

struct ipod_transport {
	const char				*name;
	void					*_reserved0;
	struct iofs_globals		*globals;
	void					*_reserved1[2];
	struct iofs_driver		*driver;
	int						(*mount)(struct ipod_transport *trans, const char *name, char *options);
	int						(*unmount)(struct ipod_transport *trans);
	void					*_reserved2;
	int						(*open)(struct ipod_dev *dev);
	int						(*status)(struct ipod_dev *dev);
	int						(*write)(struct ipod_dev *dev, const void *buf, unsigned len);
	int						(*read)(struct ipod_dev *dev, void *buf, unsigned len, int timeout, int min);
	void					(*info)(struct ipod_dev *dev, void *info);
};

struct ipod_dev {
	char					_pad0[4];
	struct iofs_driver		*driver;
	const char				*transport;
	unsigned				id;
	const char				*format;
	char					_pad1[4];
	char					*name;
	char					_pad2[4];
	unsigned				iface;
	char					_pad3[0x3c - 0x24];
	struct ipod_transport	*trans;
	void					*priv;
	char					_pad4[0x70 - 0x44];
	unsigned				flags;
	unsigned short			proto_major;
	unsigned short			proto_minor;
	char					_pad5[0x88 - 0x78];
	char					*audio;
	char					_pad6[0x110 - 0x8c];
	void					*notify;
};

struct iofs_type {
	const char				*name;
	int						size;
};

struct iofs_module {
	const char				*name;
	int						version;
	const struct iofs_type	*types;
	void					*_reserved0[6];
	struct ipod_transport	*transport;
	void					*_reserved1[7];
};

struct ipod_dev *ipod_device_add(struct ipod_transport *trans, ...);
void device_destroy(struct ipod_dev *dev);
unsigned systime_ms(void);
unsigned ipod_dev_timer(struct ipod_dev *dev);
void ipod_notify(void *notify);
void timer_setdev(struct ipod_dev *dev, unsigned ms);
void fs_log(const char *module, int level, const char *fmt, ...);
void xmlbuf_add(void *xml, const char *tag, const char *value);
void xmlbuf_addf(void *xml, const char *tag, const char *fmt, ...);

#endif

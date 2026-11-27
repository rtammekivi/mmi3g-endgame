#ifndef IPODFS_H
#define IPODFS_H

#include <inttypes.h>
#include <stdio.h>
#include <gulliver.h>

struct ipod_acp;
struct ipod_dev;
struct ipod_mount;
struct ipod_info;

struct config {
	struct config			*next;
	char					*data;
	int						len;
};

struct ipod_transport {
	const char				*name;
	void					*_reserved0;
	void					*globals;
	struct iofs_module		*module;
	void					*_reserved1;
	struct iofs_driver		*driver;
	int						(*mount)(struct ipod_transport *trans, const char *name, char *options);
	int						(*reset)(struct ipod_dev *dev);
	void					*_reserved2;
	int						(*open)(struct ipod_dev *dev);
	int						(*status)(struct ipod_dev *dev);
	int						(*write)(struct ipod_dev *dev, const void *buf, unsigned len);
	int						(*read)(struct ipod_dev *dev, void *buf, unsigned len, int timeout, int min);
	void					(*info)(struct ipod_dev *dev, struct ipod_info *info);
};

struct ipod_cmdinfo {
	signed char				size;
	unsigned char			rsp;
	unsigned short			timeout;
};

struct ipod_lingo {
	const struct ipod_cmdinfo	*cmds;
	unsigned short			ack;
	unsigned char			ncmds;
	unsigned char			width;
};

struct ipod_rx {
	unsigned char			*buf;
	unsigned char			*end;
	unsigned char			*rd;
	unsigned char			*wr;
	unsigned				cmd;
	unsigned char			*data;
	int						len;
};

struct ipod_dev {
	char					_pad0[4];
	struct iofs_driver		*driver;
	char					_pad1[0x10 - 8];
	const char				*name;
	const char				*type;
	char					_pad1a[0x1c - 0x18];
	const char				*module;
	char					_pad1b[0x24 - 0x20];
	unsigned				id;
	char					_pad2[0x2c - 0x28];
	unsigned				blksize;
	char					_pad2a[0x38 - 0x30];
	unsigned				dflags;
	struct ipod_transport	*trans;
	void					*handle;
	struct config			config;
	char					*profile;
	struct ipod_rx			rx;
	int						flags;
	unsigned short			genver;
	unsigned short			extver;
	unsigned short			audver;
	unsigned short			dispver;
	unsigned				lingoes;
	uint64_t				options;
	const char				*audio;
	unsigned				nrates;
	unsigned				rates[1];
	char					_pad5[0x110 - 0x94];
	struct ipod_mount		*mnt;
};

struct ipod_pkt {
	unsigned char			hdr[8];
	unsigned char			data[0x400];
};

#define IPOD_BE16(x)		((((x) >> 8) & 0xff) | (((x) & 0xff) << 8))
#define IPOD_BE64(x)		((((x) >> 56) & 0xff) | (((x) >> 40) & 0xff00) | (((x) >> 24) & 0xff0000) | \
							(((x) >> 8) & 0xff000000) | (((x) & 0xff000000) << 8) | (((x) & 0xff0000) << 24) | \
							(((x) & 0xff00) << 40) | (((x) & 0xff) << 56))
#define IPOD_BE32(x)		((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) & 0xff00) << 8) | (((x) & 0xff) << 24))

struct ipod_play {
	unsigned char			state;
	unsigned char			shuffle;
	unsigned char			repeat;
	uint32_t				ntracks;
	int						nchapters;
	int						caps;
	uint32_t				pos;
	uint32_t				tracklen;
	uint32_t				length;
	uint32_t				chapter;
	int						chapter_pos;
	int						chapter_len;
	unsigned				time;
};

struct ipod_limit {
	unsigned short			width;
	unsigned short			height;
	unsigned char			format;
	char					_pad0[3];
};

struct ipod_display {
	unsigned short			_unk00;
	unsigned short			block;
	unsigned				remain;
	FILE					*fp;
	unsigned				nlimits;
	struct ipod_limit		limits[8];
};

struct ipod_imghdr {
	unsigned short			width;
	unsigned short			height;
	uint32_t				stride;
};

struct ipod_image {
	int						state;
	unsigned				size;
	FILE					*fp;
	struct ipod_imghdr		hdr;
};

struct ipod_audio {
	uint32_t				rate;
	uint32_t				gain;
	uint32_t				volume;
};

struct ipod_media {
	char					_pad0[0x100];
	struct ipod_dev			*dev;
};

struct hier_node {
	unsigned				_unk00;
	unsigned				w4;
	unsigned				w8;
	unsigned				nlink;
};

struct iofs_dir {
	struct ipod_mount		*mnt;
	char					_pad0[8 - 4];
	unsigned				owner;
	short					lockcnt;
	char					_pad0a[0x5c - 0xe];
	struct iofs_dir			*parent;
	char					_pad0b[0x64 - 0x60];
	struct hier_node		*node;
	char					_pad1[0x70 - 0x68];
	unsigned				attr;
	unsigned				index;
	char					_pad2[0x100 - 0x78];
	unsigned				nstatic;
	int						count;
	const char				*menu;
	char					*dynamic;
	int						meta;
	short					hierarchy;
	short					category;
	short					subcat;
	short					first;
	short					jump[3];
	unsigned short			dflags;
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
	char					_pad4[0x46 - 0x44];
	char					name[0x401];
	char					_pad5[0x448 - 0x447];
	const char				*menu;
	char					_pad6[0x450 - 0x44c];
};

struct ipod_dirctx {
	unsigned				flags;
	int						base;
	unsigned				*parent;
};

struct ipod_dirent {
	struct iofs_dir			*dir;
	struct ipod_dirctx		ctx;
	unsigned				idx;
};

struct iofs_node {
	char					_pad0[8];
	unsigned				owner;
	short					lockcnt;
	char					_pad1[0x28 - 0xe];
	int64_t					size;
	char					_pad1b[0x50 - 0x30];
	int						x50;
	char					_pad2[0x5c - 0x54];
	struct iofs_node		*parent;
	char					_pad3[0x70 - 0x60];
	unsigned				ino;
	char					_pad3b[0x78 - 0x74];
	int						waiting;
};

struct ipod_mount {
	unsigned				mflags;
	char					_pad0[0x20 - 4];
	struct ipod_media		*media;
	char					_pad1[0x34 - 0x24];
	struct iofs_node		*node;
	char					_pad2a[0x44 - 0x38];
	unsigned				fsflags;
	char					_pad2b[0x4c - 0x48];
	unsigned				blksize;
	unsigned				frsize;
	char					_pad2c[0x5c - 0x54];
	unsigned				iosize;
	unsigned				namemax;
	char					_pad2d[0x80 - 0x64];
	char					xml[0x14];
	unsigned char			uuid[16];
	void					*op_a4;
	char					_pad2e[0xb4 - 0xa8];
	void					*devctl;
	char					_pad2f[0xbc - 0xb8];
	void					*op_bc;
	char					_pad2g[0xc4 - 0xc0];
	void					*readdir;
	void					*stat;
	char					_pad2h[0xe4 - 0xcc];
	void					*op_e4;
	char					_pad2i[0xf0 - 0xe8];
	void					*readlink;
	char					_pad2j[0x100 - 0xf4];
	void					*verify;
	void					*unmount;
	char					_pad2k1[0x10c - 0x108];
	unsigned				*table;
	char					_pad2k0[0x118 - 0x110];
	unsigned				menuid;
	char					_pad2k2[0x120 - 0x11c];
	int						shift;
	char					_pad2k3[0x6cc - 0x124];
	unsigned				ctime;
	char					_pad2k[0x7e0 - 0x6d0];
	int						mcache_on;
	char					_pad2l[0x7ec - 0x7e4];
	unsigned				mcache;
	unsigned				dbsel;
	void					*notify;
	unsigned				pbflags;
	struct ipod_play		play;
	char					_pad2[0x82c - 0x7fc - sizeof(struct ipod_play)];
	unsigned				retries;
	unsigned				timeout;
	unsigned				x834;
	int						(*background)(struct ipod_mount *mnt);
	struct ipod_display		disp;
	struct ipod_audio		audio;
	char					strings[0x800];
};

struct ipod_info {
	char					_pad0[0x80];
	char					xml[1];
};

struct ipod_strreq {
	struct ipod_mount		*mnt;
	void					*buf;
	int						id;
	unsigned				size;
	unsigned				len;
	int						skip;
	int						_unk18;
};

struct ipod_inforeq {
	struct ipod_mount		*mnt;
	void					*buf;
	unsigned				size;
	int						id;
	unsigned				type;
};

struct config_iter {
	const char				*section;
	int						seclen;
	const char				*key;
	int						keylen;
	struct config			*cfg;
	int						pos;
};

struct iofs_globals {
	char					_pad0[0x3bc];
	int						coid;
	int						code;
};

struct iofs_type {
	const char				*name;
	int						size;
};

struct iofs_fsys {
	const char				*name;
	void					*_reserved0[4];
	int						mntsize;
	int						attrsize;
	int						inodesize;
	void					*_reserved1[2];
	int						version;
	int						(*mount)(struct ipod_mount *mnt, void *arg, char *options);
};

struct iofs_module {
	const char				*name;
	int						version;
	const struct iofs_type	*types;
	void					*_reserved0[6];
	struct iofs_driver		*driver;
	struct iofs_fsys		*fsys;
	void					*_reserved1[6];
};

struct iofs_driver {
	const char				*name;
	void					*_reserved0;
	struct iofs_globals		*globals;
	struct iofs_module		*module;
	void					*_reserved1;
	int						devsize;
	int						(*init)(struct iofs_driver *driver, void *unused, char *options);
	void					*_reserved2[3];
	unsigned				(*caps)(void);
	void					*_reserved3[3];
	unsigned				(*timer)(struct ipod_dev *dev);
	void					(*info)(struct ipod_dev *dev, struct ipod_info *info);
	int						(*reset)(struct ipod_dev *dev);
	struct config			config;
	const char				*profile;
	struct ipod_acp			*acp;
	unsigned				retries;
	unsigned				timeout;
	const char				*image[3];
	int						verbose;
	int						flags;
	unsigned				x74;
};

struct ipod_acp {
	const char				*name;
	void					*_reserved0;
	void					*globals;
	const char				**type;
	void					*_reserved1;
	struct iofs_driver		*driver;
	unsigned				flags;
	unsigned				device;
	unsigned				firmware;
	unsigned				protocol;
	unsigned				devno;
	unsigned				certlen;
	int						(*open)(struct ipod_acp *acp);
	int						(*read)(struct ipod_acp *acp, unsigned char reg, void *buf, int len);
	int						(*write)(struct ipod_acp *acp, unsigned char reg, const void *buf, int len);
	int						(*ready)(struct ipod_acp *acp);
	void					(*info)(struct ipod_acp *acp, void *xml);
	unsigned char			cert[0x800];
};

#define IPOD_AUTHOK			0x00000020
#define IPOD_AUTHPEND		0x00000800
#define IPOD_DIGAUDIO		0x00000040
#define IPOD_GENERALONLY	0x00000010
#define IPOD_DISPLAY		0x00008000
#define IPOD_AUTH			0x00080000
#define IPOD_EXTPWR			0x00010000
#define IPOD_CHANGED		0x00020000
#define IPOD_SLEEP			0x00040000

void ipod_dump(const void *buf, int len);
int ipod_send_general(struct ipod_dev *dev, unsigned cmd, void *pkt, int len);
int ipod_command(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, unsigned rsp, int (*handler)(void *arg, int status, unsigned char *data, int len), void *arg);
int ipod_request(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, void *rsp, int rsplen);
int ipod_query(struct ipod_dev *dev, unsigned cmd, void *rsp, int rsplen);
int ipod_simple(struct ipod_dev *dev, unsigned cmd);
void device_verify(struct ipod_dev *dev);
uint64_t systime_ns(void);
unsigned systime_ms(void);
void fs_log(const char *module, int level, const char *fmt, ...);
void xmlbuf_add(void *xml, const char *tag, const char *value);
void xmlbuf_addf(void *xml, const char *tag, const char *fmt, ...);

#endif

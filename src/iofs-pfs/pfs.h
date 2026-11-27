#ifndef PFS_H
#define PFS_H

#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>

struct pfs_dev;
struct pfs_mount;

struct iofs_driver;
struct iofs_fsys;

struct iofs_size {
	const char				*name;
	int						size;
};

struct iofs_module_hdr {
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

struct iofs_driver {
	const char				*name;
	void					*_reserved0;
	void					*globals;
	struct iofs_module_hdr	*module;
	void					*_reserved1;
	int						devsize;
	int						(*init)(struct iofs_driver *drv, void *unused, char *options);
	void					*_reserved2[3];
	int						(*cmd)();
	void					*_reserved3[3];
	int						(*timer)(struct pfs_dev *dev);
	void					(*info)(struct pfs_dev *dev, void *xml);
	void					*_reserved4[2];
	struct pfs_drmlib		*drmlib;
	struct ptp_driver		*ptp;
	int						verbose;
	int						x54;
	int						refs;
	int						x5c;
	int						getsize;
	void					*getbuf;
	int						bufsize;
	int						device[3];
	int						unique;
};

struct pfs_entry {
	uint64_t				size;
	unsigned				handle;
	unsigned				mode;
	const char				*name;
	unsigned				mtime;
};

struct pfs_dirctx {
	int						has_parent;
	unsigned				index;
};

struct fsinode;
struct iofs_dir;

struct pfs_dev {
	void					*_reserved0;
	struct iofs_driver		*driver;
	const char				*bus;
	int						version;
	const char				*name;
	const char				*type;
	void					*x18;
	const char				*module;
	int						iface;
	char					_pad1[0x2c - 0x24];
	unsigned				blksize;
	char					_pad2[0x38 - 0x30];
	unsigned				dflags;
	unsigned				status;
	int						(*stat)(struct pfs_dev *dev, struct pfs_dirctx *ctx, struct fsinode *ino, int flags);
	int						(*readlink)(struct pfs_dev *dev, struct pfs_dirctx *ctx, int a, int b);
	int						(*read)(struct pfs_dev *dev, struct pfs_dirctx *ctx, void *buf, int len, int64_t off);
	void					*_reserved4c;
	int						(*readdir)(struct pfs_dev *dev, struct pfs_dirctx *ctx, struct pfs_entry *ent, int n, int how);
	int						(*devctl)();
	int						(*info)(struct pfs_dev *dev, void *xml);
	int						(*notify)(struct pfs_dev *dev, struct pfs_dirctx *ctx, int (*cb)(), struct iofs_dir *dir);
	int						(*verify)(struct pfs_dev *dev);
	char					_pad4[0x68 - 0x64];
	void					(*close)(struct pfs_dev *dev, struct pfs_dirctx *ctx, int a, int b);
	void					(*unmount)(struct pfs_dev *dev);
	unsigned				getsize;
	void					*getbuf;
	int						unique;
};

struct pfs_media {
	char					_pad0[0x100];
	struct pfs_dev			*dev;
};

struct hier_node {
	unsigned				w0;
	unsigned				w4;
	int						size;
	unsigned				mtime;
};

struct hier_dir {
	unsigned				w0;
	unsigned				w4;
	unsigned				w8;
	unsigned				w12;
};

struct iofs_buf {
	char					_pad0[0x1c];
	unsigned				blkno;
	unsigned				nblk;
	char					_pad1[0x2a - 0x24];
	short					flags;
	void					*data;
};

struct mtp_op {
	unsigned short			code;
	unsigned				tranid;
	unsigned				nparams;
	unsigned				params[5];
	int						(*get_code)(struct mtp_op *o, unsigned short *code);
	int						(*get_nparams)(struct mtp_op *o, unsigned *n);
	int						(*get_param)(struct mtp_op *o, unsigned i, unsigned *v);
	int						(*get_tranid)(struct mtp_op *o, unsigned *id);
	int						(*set_code)(struct mtp_op *o, unsigned short code, int reset);
	int						(*add_param)(struct mtp_op *o, unsigned v);
	int						(*set_tranid)(struct mtp_op *o, unsigned id);
};

struct mtp_resp {
	unsigned short			code;
	unsigned				tranid;
	unsigned				nparams;
	unsigned				params[5];
	int						(*get_code)(struct mtp_resp *r, unsigned short *code);
	int						(*get_nparams)(struct mtp_resp *r, unsigned *n);
	int						(*get_param)(struct mtp_resp *r, unsigned i, unsigned *v);
	int						(*get_tranid)(struct mtp_resp *r, unsigned *id);
	int						(*set_code)(struct mtp_resp *r, unsigned short code, int reset);
	int						(*add_param)(struct mtp_resp *r, unsigned v);
	int						(*set_tranid)(struct mtp_resp *r, unsigned id);
	void					(*reset)(struct mtp_resp *r);
};

struct mtp_event {
	unsigned short			code;
	unsigned				tranid;
	unsigned				nparams;
	unsigned				params[3];
	int						(*get_code)(struct mtp_event *e, unsigned short *code);
	int						(*get_nparams)(struct mtp_event *e, unsigned *n);
	int						(*get_param)(struct mtp_event *e, unsigned i, unsigned *v);
	int						(*get_tranid)(struct mtp_event *e, unsigned *id);
	int						(*set_code)(struct mtp_event *e, unsigned short code, int reset);
	int						(*add_param)(struct mtp_event *e, unsigned v);
	int						(*set_tranid)(struct mtp_event *e, unsigned id);
};

struct mtp_transport {
	int						type;
	void					*priv;
	int						(*open)(struct mtp_transport *t, void *arg, int a, int b);
	void					(*close)(struct mtp_transport *t);
	int						(*send_op)(struct mtp_transport *t, struct mtp_op *op);
	int						(*get_resp)(struct mtp_transport *t, struct mtp_resp *resp);
	int						(*f18)();
	void					(*cancel)(struct mtp_transport *t);
	int						(*f20)(struct mtp_transport *t, unsigned short *code);
	int						(*f24)();
	int						(*f28)();
	int						(*set_timeouts)(struct mtp_transport *t, unsigned rd, unsigned rd_hi, unsigned wr, unsigned wr_hi);
	int						(*data_begin)(struct mtp_transport *t, unsigned *len);
	int						(*data_read)(struct mtp_transport *t, void *buf, unsigned size, unsigned *nread);
	int						(*data_send_begin)(struct mtp_transport *t, unsigned len);
	int						(*data_write)(struct mtp_transport *t, void *buf, unsigned len);
	int						(*data_abort)(struct mtp_transport *t);
	int						(*data_end)(struct mtp_transport *t);
	int						(*f48)();
	int						(*f4c)();
	int						(*f50)();
};

struct mtp_devinfo {
	unsigned short			std_version;
	unsigned				vendor_ext_id;
	unsigned short			vendor_ext_version;
	wchar_t					*vendor_ext_desc;
	unsigned short			functional_mode;
	unsigned				nops;
	unsigned short			*ops;
	unsigned				nevents;
	unsigned short			*events;
	unsigned				nprops;
	unsigned				*props;
	unsigned				ncapture;
	unsigned short			*capture;
	unsigned				nplayback;
	unsigned short			*playback;
	wchar_t					*manufacturer;
	wchar_t					*model;
	wchar_t					*device_version;
	wchar_t					*serial;
	unsigned				x4c;
	int						(*get_std_version)(struct mtp_devinfo *info, unsigned short *v);
	int						(*get_vendor_ext_id)(struct mtp_devinfo *info, unsigned *v);
	int						(*get_vendor_ext_version)(struct mtp_devinfo *info, unsigned short *v);
	int						(*get_vendor_ext_desc)(struct mtp_devinfo *info, wchar_t **s);
	int						(*get_functional_mode)(struct mtp_devinfo *info, unsigned short *v);
	int						(*get_ops)(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
	int						(*get_events)(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
	int						(*get_props)(struct mtp_devinfo *info, unsigned *n, unsigned **codes);
	int						(*get_capture)(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
	int						(*get_playback)(struct mtp_devinfo *info, unsigned *n, unsigned short **codes);
	int						(*get_manufacturer)(struct mtp_devinfo *info, wchar_t **s);
	int						(*get_model)(struct mtp_devinfo *info, wchar_t **s);
	int						(*get_device_version)(struct mtp_devinfo *info, wchar_t **s);
	int						(*get_serial)(struct mtp_devinfo *info, wchar_t **s);
	int						(*parse)(struct mtp_devinfo *info, void *data, unsigned len);
};

struct mtp_storageinfo {
	int						(*get_id)(struct mtp_storageinfo *si, unsigned *v);
	int						(*get_storage_type)(struct mtp_storageinfo *si, unsigned short *v);
	int						(*get_fs_type)(struct mtp_storageinfo *si, unsigned short *v);
	int						(*get_access)(struct mtp_storageinfo *si, unsigned short *v);
	int						(*get_max_capacity)(struct mtp_storageinfo *si, unsigned long long *v);
	int						(*get_free_space)(struct mtp_storageinfo *si, unsigned long long *v);
	int						(*get_free_objects)(struct mtp_storageinfo *si, unsigned *v);
	int						(*get_desc)(struct mtp_storageinfo *si, wchar_t **s);
	int						(*get_volume_label)(struct mtp_storageinfo *si, wchar_t **s);
	int						(*parse)(struct mtp_storageinfo *si, void *data, unsigned len, unsigned id);
	unsigned				id;
	unsigned short			storage_type;
	unsigned short			fs_type;
	unsigned short			access;
	unsigned long long		max_capacity;
	unsigned long long		free_space;
	unsigned				free_objects;
	wchar_t					*desc;
	wchar_t					*volume_label;
	int						x50;
};

struct mtp_objinfo {
	unsigned				handle;
	unsigned				storage_id;
	unsigned short			format;
	unsigned short			protection;
	unsigned				compressed_size;
	unsigned short			thumb_format;
	unsigned				thumb_compressed_size;
	unsigned				thumb_width;
	unsigned				thumb_height;
	unsigned				image_width;
	unsigned				image_height;
	unsigned				image_bit_depth;
	unsigned				parent;
	unsigned short			association_type;
	unsigned				association_desc;
	unsigned				sequence_number;
	wchar_t					*filename;
	wchar_t					*date_created;
	wchar_t					*date_modified;
	wchar_t					*keywords;
	int						x4c;
	int						(*get_handle)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_handle)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_storage_id)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_storage_id)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_format)(struct mtp_objinfo *oi, unsigned short *v);
	int						(*set_format)(struct mtp_objinfo *oi, unsigned short v);
	int						(*get_protection)(struct mtp_objinfo *oi, unsigned short *v);
	int						(*set_protection)(struct mtp_objinfo *oi, unsigned short v);
	int						(*get_compressed_size)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_compressed_size)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_thumb_format)(struct mtp_objinfo *oi, unsigned short *v);
	int						(*set_thumb_format)(struct mtp_objinfo *oi, unsigned short v);
	int						(*get_thumb_compressed_size)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_thumb_compressed_size)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_thumb_width)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_thumb_width)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_thumb_height)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_thumb_height)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_image_width)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_image_width)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_image_height)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_image_height)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_image_bit_depth)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_image_bit_depth)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_parent)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_parent)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_association_type)(struct mtp_objinfo *oi, unsigned short *v);
	int						(*set_association_type)(struct mtp_objinfo *oi, unsigned short v);
	int						(*get_association_desc)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_association_desc)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_sequence_number)(struct mtp_objinfo *oi, unsigned *v);
	int						(*set_sequence_number)(struct mtp_objinfo *oi, unsigned v);
	int						(*get_filename)(struct mtp_objinfo *oi, wchar_t **s);
	int						(*set_filename)(struct mtp_objinfo *oi, const wchar_t *s);
	int						(*get_date_created)(struct mtp_objinfo *oi, wchar_t **s);
	int						(*set_date_created)(struct mtp_objinfo *oi, const wchar_t *s);
	int						(*get_date_modified)(struct mtp_objinfo *oi, wchar_t **s);
	int						(*set_date_modified)(struct mtp_objinfo *oi, const wchar_t *s);
	int						(*get_keywords)(struct mtp_objinfo *oi, wchar_t **s);
	int						(*set_keywords)(struct mtp_objinfo *oi, const wchar_t *s);
	int						(*parse)(struct mtp_objinfo *oi, void *data, unsigned len, unsigned handle);
	int						(*copy)(struct mtp_objinfo *oi, struct mtp_objinfo *src);
	int						(*serialize)(struct mtp_objinfo *oi, void *data, unsigned size, unsigned *len);
};

struct mtp_propval {
	unsigned short			type;
	unsigned				size;
	unsigned				count;
	union {
		wchar_t				*str;
		void				*arr;
		unsigned char		raw[16];
	}						u;
};

struct mtp_objprop {
	unsigned				handle;
	unsigned				code;
	unsigned short			datatype;
	struct mtp_propval		val;
};

struct mtp_propdesc {
	unsigned				code;
	unsigned short			datatype;
	unsigned char			getset;
	struct mtp_propval		current;
	struct mtp_propval		deflt;
	unsigned char			form_flag;
	int						nenum;
	struct mtp_propval		*enum_vals;
	struct mtp_propval		min;
	struct mtp_propval		max;
	struct mtp_propval		step;
	int						xa0;
	int						(*get_code)(struct mtp_propdesc *pd, unsigned *v);
	int						(*get_datatype)(struct mtp_propdesc *pd, unsigned short *v);
	int						(*get_getset)(struct mtp_propdesc *pd, unsigned char *v);
	int						(*get_default)(struct mtp_propdesc *pd, struct mtp_propval *v);
	int						(*get_current)(struct mtp_propdesc *pd, struct mtp_propval *v);
	int						(*get_form_flag)(struct mtp_propdesc *pd, unsigned char *v);
	int						(*get_range)(struct mtp_propdesc *pd, struct mtp_propval *min, struct mtp_propval *max, struct mtp_propval *step);
	int						(*get_enum_count)(struct mtp_propdesc *pd, int *n);
	int						(*get_enum)(struct mtp_propdesc *pd, int *n, struct mtp_propval **vals);
	int						(*parse)(struct mtp_propdesc *pd, void *data, unsigned len);
};

struct mtp_objpropdesc {
	unsigned				code;
	unsigned short			datatype;
	unsigned char			getset;
	struct mtp_propval		deflt;
	unsigned char			form_flag;
	unsigned				group;
	int						nenum;
	struct mtp_propval		*enum_vals;
	struct mtp_propval		min;
	struct mtp_propval		max;
	struct mtp_propval		step;
	int						x88;
	int						(*get_code)(struct mtp_objpropdesc *pd, unsigned *v);
	int						(*get_datatype)(struct mtp_objpropdesc *pd, unsigned short *v);
	int						(*get_getset)(struct mtp_objpropdesc *pd, unsigned char *v);
	int						(*get_default)(struct mtp_objpropdesc *pd, struct mtp_propval *v);
	int						(*get_group)(struct mtp_objpropdesc *pd, unsigned *v);
	int						(*get_form_flag)(struct mtp_objpropdesc *pd, unsigned char *v);
	int						(*get_range)(struct mtp_objpropdesc *pd, struct mtp_propval *min, struct mtp_propval *max, struct mtp_propval *step);
	int						(*get_enum_count)(struct mtp_objpropdesc *pd, int *n);
	int						(*get_enum)(struct mtp_objpropdesc *pd, int *n, struct mtp_propval **vals);
	int						(*parse)(struct mtp_objpropdesc *pd, void **p, unsigned len);
	int						(*clone)(struct mtp_objpropdesc *pd, struct mtp_objpropdesc **out);
};

struct mtp_objpropdesc_enum {
	int						(*next)(struct mtp_objpropdesc_enum *e, unsigned n, struct mtp_objpropdesc **out, unsigned *fetched);
	int						(*reset)(struct mtp_objpropdesc_enum *e);
	int						(*skip)(struct mtp_objpropdesc_enum *e, unsigned n);
	int						(*clone)(struct mtp_objpropdesc_enum *e, struct mtp_objpropdesc_enum **out);
	struct mtp_objpropdesc	**arr;
	unsigned				pos;
	unsigned				count;
};

struct mtp_objpropdesc_list {
	struct mtp_objpropdesc	**arr;
	unsigned				count;
	int						(*get_count)(struct mtp_objpropdesc_list *l, unsigned *n);
	int						(*get_enum)(struct mtp_objpropdesc_list *l, struct mtp_objpropdesc_enum **out);
	void					(*clear)(struct mtp_objpropdesc_list *l);
	int						(*parse)(struct mtp_objpropdesc_list *l, void **p, unsigned len);
	int						(*clone)(struct mtp_objpropdesc_list *l, struct mtp_objpropdesc_list **out);
};

struct mtp_objpropdesc_list_enum {
	int						(*next)(struct mtp_objpropdesc_list_enum *e, unsigned n, struct mtp_objpropdesc_list **out, unsigned *fetched);
	int						(*reset)(struct mtp_objpropdesc_list_enum *e);
	int						(*skip)(struct mtp_objpropdesc_list_enum *e, unsigned n);
	int						(*clone)(struct mtp_objpropdesc_list_enum *e, struct mtp_objpropdesc_list_enum **out);
	struct mtp_objpropdesc_list	**arr;
	unsigned				pos;
	unsigned				count;
};

struct mtp_interdep {
	int						(*parse)(struct mtp_interdep *l, void **p, unsigned len);
	int						(*get_enum)(struct mtp_interdep *l, struct mtp_objpropdesc_list_enum **out);
	void					(*clear)(struct mtp_interdep *l);
	unsigned				(*get_count)(struct mtp_interdep *l);
	struct mtp_objpropdesc_list	**arr;
	unsigned				count;
};

struct mtp_device;

struct mtp_vendorext {
	int						(*set_mode)(struct mtp_vendorext *x, unsigned mode, unsigned short *code);
	int						(*get_version)(struct mtp_vendorext *x, struct mtp_devinfo *info, int *is_mtp, unsigned *version);
	struct mtp_device		**priv;
};

struct mtp_buffer {
	void					*(*data)(struct mtp_buffer *b);
	unsigned				(*size)(struct mtp_buffer *b);
	int						(*alloc)(struct mtp_buffer *b, unsigned size);
	int						(*grow)(struct mtp_buffer *b, unsigned size);
	int						(*shrink)(struct mtp_buffer *b, unsigned limit, unsigned size);
	void					*ptr;
	unsigned				len;
};

struct mtp_device_data {
	unsigned				session;
	int						tranid;
	unsigned short			x8;
	int						xc;
	int						x10;
	struct mtp_buffer		buf;
	struct mtp_op			op;
	struct mtp_resp			resp;
	struct mtp_transport	*t;
	int						xb0;
	int						xb4;
	int						xb8;
};

struct mtp_device {
	int						(*ops[0x40])();
	struct mtp_device_data	*d;
};

struct hier_dirnode {
	unsigned				w0;
	unsigned				w4;
	unsigned				w8;
	unsigned				nlink;
};

struct iofs_dir {
	struct pfs_mount		*mnt;
	char					_pad0a[0x28 - 4];
	int64_t					size;
	char					_pad0[0x4c - 0x30];
	unsigned				flags;
	char					_pad1[0x5c - 0x50];
	struct iofs_dir			*parent;
	char					_pad2[0x64 - 0x60];
	struct hier_dirnode		*node;
	char					_pad3[0x6c - 0x68];
	void					*strategy;
	unsigned				attr;
	unsigned				index;
	int						x78;
};

struct fsinode {
	unsigned				ino;
	unsigned				handle;
	struct iofs_dir			*dir;
	unsigned				flags;
	char					_pad1[0x14 - 0x10];
	unsigned				mode;
	uint64_t				serial;
	uint64_t				size;
	unsigned				x28;
	unsigned				x2c;
	unsigned				blksize;
	unsigned				nlink;
	unsigned				mtime;
	unsigned				atime;
	unsigned				ctime;
	unsigned short			namelen;
	char					name[1];
};

struct pfs_mount {
	unsigned				mflags;
	char					_pad0[0x20 - 4];
	struct pfs_media		*media;
	const char				*name;
	char					_pad1[0x4c - 0x28];
	unsigned				namemax;
	char					_pad2[0x54 - 0x50];
	unsigned				inodesize;
	char					_pad3[0x5c - 0x58];
	unsigned				iosize;
	unsigned				blkshift;
	char					_pad4[0x80 - 0x64];
	char					xml[0x24];
	void					*op_a4;
	char					_pad5[0xb0 - 0xa8];
	void					*op_b0;
	void					*devctl;
	void					*op_b8;
	void					*op_bc;
	char					_pad6[0xc4 - 0xc0];
	void					*readdir;
	void					*stat;
	char					_pad7[0xe4 - 0xcc];
	void					*op_e4;
	char					_pad8[0xf0 - 0xe8];
	void					*readlink;
	char					_pad9[0x100 - 0xf4];
	void					*verify;
	void					(*unmount)(struct pfs_mount *mnt);
	char					_pad9a[0x10c - 0x108];
	unsigned				*nodes;
	char					_pad9b[0x120 - 0x110];
	int						shift;
	char					_pad10[0x6cc - 0x124];
	unsigned				ctime;
	char					_pad11[0x7ec - 0x6d0];
	unsigned				suboptflags;
};

struct subopt_ctx {
	struct {
		const char			*name;
		unsigned			any;
	}						log;
	int						arg;
};

struct iofs_fsys {
	const char				*name;
	void					*_reserved0[4];
	int						mntsize;
	int						attrsize;
	int						inodesize;
	void					*_reserved1[2];
	int						version;
	int						(*mount)(struct pfs_mount *mnt, void *arg, char *options);
};

typedef struct iohelper iohelper_t;
struct iohelper_data {
	unsigned char			*buf;
	unsigned				cached;
	unsigned				rsize;
	unsigned				wsize;
	int						fd;
	unsigned				tranid;
	int						arg;
	int						eof;
	unsigned short			op;
	int						p1;
	int						p2;
	int						mode;
	void					*tmp;
	unsigned				tmpsize;
};

struct iohelper {
	struct iohelper_data	*d;
	int						(*init)(iohelper_t *h, unsigned rsize, unsigned wsize, int fd, int arg);
	int						(*deinit)(iohelper_t *h);
	int						(*read)(iohelper_t *h, void *buf, unsigned size, unsigned *nread);
	int						(*write)(iohelper_t *h, const void *buf, unsigned size);
	int						(*flush)(iohelper_t *h);
	int						(*cancel)();
	int						(*reset_device)();
	int						(*nop)();
	int						(*get_mode)(iohelper_t *h);
	unsigned				(*get_cached)(iohelper_t *h);
	void					(*reset)(iohelper_t *h);
	void					(*set_op)(iohelper_t *h, unsigned short op, int p1, int p2);
};

int iohelper_create(iohelper_t *h);
void iohelper_destroy(iohelper_t *h);

extern unsigned pfs_iohelper_debug;
extern int pfs_debug;
extern unsigned pfs_log_flags;
extern FILE *pfs_logfp;
extern char *__progname;

void fs_log(const char *module, int level, const char *fmt, ...);
void xmlbuf_add(void *xml, const char *tag, const char *value);
void xmlbuf_del(void *xml, const char *tag);
void xmlbuf_addf(void *xml, const char *tag, const char *fmt, ...);
int device_init(struct pfs_dev *dev);
void device_nomedia(struct pfs_dev *dev);
struct pfs_dev *device_alloc(struct iofs_driver *drv);
void device_destroy(struct pfs_dev *dev);
int hier_alloc(struct pfs_mount *mnt, unsigned sum, unsigned handle);
struct hier_dir *hier_getdir(struct pfs_mount *mnt, int idx, int create);
void hier_free(struct pfs_mount *mnt, int idx);
void mcache_fsinode_set(struct pfs_mount *mnt, int idx, struct fsinode *ino);
unsigned path_sum(const char *path);
int copyuri(char *dst, int size, const char *src, const char *reserved);
int suboptif(struct subopt_ctx *ctx, char **value);
int suboptfs(struct pfs_mount *mnt, struct subopt_ctx *ctx, char **value);

int ptp_read(int fd, void *buf, int nbytes);
int ptp_write(int fd, void *buf, int nbytes);
int ptp_cancel(int fd, unsigned tranid);
int pfs_mtp_log(const char *fmt, ...);
void buffer_init(struct mtp_buffer *b);
void buffer_free(struct mtp_buffer *b);
void mtp_op_init(struct mtp_op *o);
void mtp_op_deinit(struct mtp_op *o);
void mtp_resp_init(struct mtp_resp *r);
void mtp_resp_deinit(struct mtp_resp *r);
void mtp_devinfo_init(struct mtp_devinfo *info);
void mtp_devinfo_free(struct mtp_devinfo *info);
void mtp_storageinfo_init(struct mtp_storageinfo *si);
void mtp_storageinfo_free(struct mtp_storageinfo *si);
void mtp_objinfo_init(struct mtp_objinfo *oi);
void mtp_objinfo_free(struct mtp_objinfo *oi);
void mtp_propdesc_init(struct mtp_propdesc *pd);
void mtp_propdesc_free(struct mtp_propdesc *pd);
int mtp_propval_read(void **p, unsigned len, unsigned short type, struct mtp_propval *v);
int mtp_propval_array_read(void **p, unsigned len, unsigned short type, struct mtp_propval **vals, int *n);
void mtp_propval_init(struct mtp_propval *v);
int mtp_propval_free(struct mtp_propval *v);
int mtp_propval_copy(struct mtp_propval *dst, struct mtp_propval *src);
int mtp_propval_set_type(struct mtp_propval *v, unsigned short type, unsigned count);
int mtp_propval_size(struct mtp_propval *v, unsigned *size);
int mtp_propval_write(void **p, unsigned len, struct mtp_propval *v);
void mtp_objpropdesc_init(struct mtp_objpropdesc *pd);
void mtp_objpropdesc_free(struct mtp_objpropdesc *pd);
int mtp_proplist_size(struct mtp_objprop *list, unsigned count, unsigned *size);
int mtp_proplist_write(void **p, unsigned size, unsigned count, struct mtp_objprop *list);
int mtp_proplist_read(void **p, unsigned len, unsigned *count, struct mtp_objprop **list);
int mtp_string_read(void **p, unsigned len, wchar_t **s);
int mtp_scalar_write(void **p, unsigned size, void *src);
int mtp_string_write(void **p, unsigned len, const wchar_t *s);
int mtp_scalar_read(void **p, unsigned size, unsigned dstsize, void *dst);
int mtp_array_read(void **p, unsigned len, unsigned elemsize, unsigned memsize, void **arr, unsigned *count);
int mtp_array_write(void **p, unsigned len, unsigned elemsize, unsigned count, void *arr);
int mtp_transport_type(struct mtp_device *dev, void *arg, unsigned *type);
int mtp_transport_init(struct mtp_transport *t, int type);
void mtp_transport_deinit(struct mtp_transport *t);
int mtp_execute(struct mtp_device *dev, unsigned rsize, unsigned *len, unsigned wlen);
int mtp_is_connected(struct mtp_device *dev);
int mtp_in_session(struct mtp_device *dev);
unsigned mtp_next_tranid(struct mtp_device *dev);
int pfs_fmtname(char *buf, int size, struct pfs_entry *ent, unsigned idx, int unique);
struct pfs_mtp;
void pfs_set_name(struct pfs_mtp *p, const char *path);

#endif

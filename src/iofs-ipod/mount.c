#include <errno.h>
#include <fnmatch.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
#include <pthread.h>
#include "ipodfs.h"

__SRCVERSION("mount.c $Rev$");

void config_iter_init(struct iofs_driver *driver, struct config_iter *it, const char *section, const char *key, int cont);
char *config_iter_next(struct config_iter *it);
int ipod_display_get_limits(struct ipod_mount *mnt);
int ipod_display_next(struct ipod_mount *mnt);
void ipod_play_state(struct ipod_mount *mnt, int stopped);
int ipod_play_ntracks(struct ipod_mount *mnt);
int ipod_pulse(struct ipod_dev *dev, int code);
int ipod_verify(struct ipod_mount *mnt);
int ipod_notify(struct ipod_mount *mnt);
int ipod_devctl();
int ipod_dir_prepare();
int ipod_stat_entry(struct ipod_mount *mnt, struct iofs_entry *ent, unsigned flags, const char *name);
int ipod_blkmap();
int ipodfs_readlink(struct ipod_mount *mnt, struct iofs_node *a, char *buf);
void ipod_control_notify(struct ipod_mount *mnt);
int acp_signature(struct ipod_dev *dev);
int ipod_connect(struct ipod_dev *dev);
void device_verify(struct ipod_dev *dev);
void device_init(struct ipod_dev *dev);
void device_nomedia(struct ipod_dev *dev);
void device_destroy(struct ipod_dev *dev);
int ipod_play_path(struct ipod_mount *mnt, char *buf, size_t size);
struct iofs_node *attr_open(struct ipod_mount *mnt, struct hier_node *dir, unsigned ino);
void attr_close(struct ipod_mount *mnt, struct iofs_node *a, int x, int y);
char *config_value(struct config *cfg, const char *section, const char *key);
void notify(struct iofs_node *node);
void timer_setdev(struct ipod_dev *dev, unsigned ms);
unsigned strtosize(const char *str, char **end, unsigned min, unsigned max);
int suboptfs();
int ipod_mount_event(struct ipod_mount *mnt);
int ipod_readdir_menu(struct ipod_mount *mnt, struct iofs_dir *dir, unsigned *parent, unsigned pos);
unsigned ipod_menu_count(struct iofs_dir *dir);
void *ipod_menu_item(struct iofs_dir *dir, unsigned idx, unsigned *count);
char *ipod_menu_attr(struct ipod_mount *mnt, void *item, const char *name);
char *ipod_menu_name(struct ipod_mount *mnt, void *item);
int ipod_menu_list(struct iofs_dir *dir, unsigned pos, unsigned n, int (*cb)(struct iofs_dir *dir, void *arg, int idx, const char *name, int len), void *arg);
int ipodfs_readdir(struct ipod_mount *mnt, struct iofs_dir *dir, unsigned *parent, unsigned pos);
int ipod_fmtname(char *buf, int size, const char *name, int idx);
unsigned path_sum(const char *path);
int hier_alloc(struct ipod_mount *h, unsigned sum, int idx);
struct hier_node *hier_getdir(struct ipod_mount *h, int idx, int create);
void hier_free(struct ipod_mount *h, int idx);
void mcache_set(struct ipod_mount *h, int idx, int type, const void *data, int len);

void ipod_info(struct ipod_dev *dev, struct ipod_mount *mnt)
{
	void					*xml, *x2;
	struct ipod_pkt			pkt;
	unsigned char			rsp[0x401];
	struct config_iter		it;
	char					name[33];
	char					idbuf[12];
	unsigned				swver;
	const char				*swstr, *color, *type, *size, *generation, *number;
	unsigned				id;
	const char				*key, *val;
	int						pass;
	char					*v, *c, *p, *q;
	unsigned				n, i;
	unsigned char			*u;

	swver = 0;
	swstr = NULL;
	color = NULL;
	type = NULL;
	size = NULL;
	generation = NULL;
	number = NULL;
	id = 0;
	x2 = mnt->xml;
	xmlbuf_add(x2, "media", NULL);
	xmlbuf_add(x2, "device", "iPod");
	rsp[0x400] = 0;
	xmlbuf_add(x2, "protocol", NULL);
	if ((dev->flags & 1) || dev->extver <= 0x104) {
		if (dev->genver != 0)
			xmlbuf_addf(mnt->xml, "general", "%u.%02u", dev->genver >> 8, dev->genver & 0xff);
		else
			xmlbuf_add(mnt->xml, "general", "NV");
	}
	if (dev->dispver != 0)
		xmlbuf_addf(mnt->xml, "display_remote", "%u.%02u", dev->dispver >> 8, dev->dispver & 0xff);
	if (dev->flags & 2)
		xmlbuf_addf(mnt->xml, "extended", "%u.%02u", dev->extver >> 8, dev->extver & 0xff);
	if (dev->audver != 0)
		xmlbuf_addf(mnt->xml, "digital_audio", "%u.%02u", dev->audver >> 8, dev->audver & 0xff);
	xml = mnt->xml;
	xmlbuf_add(xml, NULL, NULL);
	if (dev->genver > 0xff) {
		if (ipod_request(dev, 7, &pkt, sizeof(pkt), rsp, 0x400) == 0)
			xmlbuf_add(xml, "name", rsp);
		if (ipod_request(dev, 11, &pkt, sizeof(pkt), rsp, 0x400) == 0)
			xmlbuf_add(mnt->xml, "serial", rsp);
	} else if (ipod_request(dev, 0x40014, &pkt, sizeof(pkt), rsp, 0x400) == 0) {
		if (dev->extver <= 0x106)
			rsp[11] = 0;
		xmlbuf_add(mnt->xml, "name", rsp);
	}
	switch (dev->extver) {
	case 0x100:
		swver = 0x20100;
		color = "white";
		generation = "3";
		type = "iPod";
		break;
	case 0x101:
		swver = 0x10000;
		type = "iPod mini";
		generation = "1";
		break;
	case 0x102:
		swver = 0x20200;
		swstr = "2.3.0";
		generation = "3";
		type = "iPod";
		break;
	case 0x103:
		swver = 0x10100;
		type = "iPod mini";
		generation = "1";
		break;
	case 0x104:
		swver = 0x30000;
		swstr = "3.0.1";
		generation = "4";
		type = "iPod";
		break;
	}
	if (dev->genver > 0xff) {
		if (ipod_request(dev, 9, &pkt, sizeof(pkt), rsp, 0x400) == 0) {
			swver = rsp[0] << 16 | rsp[1] << 8 | rsp[2];
			swstr = NULL;
		}
		if (ipod_request(dev, 13, &pkt, sizeof(pkt), rsp, 0x400) == 0) {
			key = NULL;
			val = NULL;
			id = IPOD_BE32(UNALIGNED_RET32(rsp));
			number = (char *)rsp + 4;
			for (pass = 1; pass <= 2; pass++) {
				switch (pass) {
				case 1:
					key = "id";
					sprintf(idbuf, "%08X", id);
					val = idbuf;
					break;
				case 2:
					key = "ipod";
					val = number;
					break;
				}
				config_iter_init((struct iofs_driver *)dev, &it, "models", key, 1);
				while ((v = config_iter_next(&it)) != NULL) {
					if ((c = strchr(v, ',')) == NULL || (n = c - v) > 31)
						continue;
					memcpy(name, v, n);
					name[n] = '\0';
					if (fnmatch(name, val, 0) != 0)
						continue;
					c++;
					if (c != NULL && *c != '\0')
						p = strcpy(_alloca(strlen(c) + 1), c);
					else
						p = "";
					if ((q = strchr(p, ',')) != NULL)
						*q++ = '\0';
					if (*p != '\0')
						generation = p;
					if ((p = q) != NULL) {
						if ((q = strchr(p, ',')) != NULL)
							*q++ = '\0';
						if (*p != '\0')
							type = p;
					}
					if ((p = q) != NULL) {
						if ((q = strchr(p, ',')) != NULL)
							*q++ = '\0';
						if (*p != '\0')
							size = p;
					}
					if ((p = q) != NULL) {
						if ((q = strchr(p, ',')) != NULL)
							*q = '\0';
						if (*p != '\0')
							color = p;
					}
					break;
				}
			}
		}
	}
	if (swver != 0)
		xmlbuf_addf(mnt->xml, "swversion", "%u.%u.%u", swver >> 16, (swver >> 8) & 0xff, swver & 0xff);
	if (swstr != NULL)
		xmlbuf_add(mnt->xml, "swversion", swstr);
	x2 = mnt->xml;
	xmlbuf_add(x2, "model", NULL);
	if (id != 0)
		xmlbuf_addf(x2, "id", "0x%08X", id);
	if (number != NULL)
		xmlbuf_add(mnt->xml, "number", number);
	if (generation != NULL)
		xmlbuf_add(mnt->xml, "generation", generation);
	if (type != NULL)
		xmlbuf_add(mnt->xml, "type", type);
	if (size != NULL)
		xmlbuf_add(mnt->xml, "size", size);
	if (color != NULL)
		xmlbuf_add(mnt->xml, "color", color);
	xmlbuf_add(mnt->xml, NULL, NULL);
	if ((id & 0xffff0000) == 0xc0000 && swver == 0x10000)
		dev->flags |= swver;
	if (dev->genver > 0x104) {
		xml = mnt->xml;
		xmlbuf_add(xml, "options", NULL);
		xmlbuf_addf(xml, "value", "%#llx", dev->options);
		if (dev->options & 1)
			xmlbuf_add(xml, "video", "");
		if (dev->options & 2)
			xmlbuf_add(mnt->xml, "line-out", "");
		if (dev->options & 4)
			xmlbuf_add(mnt->xml, "phone", "");
		xmlbuf_add(mnt->xml, NULL, NULL);
	}
	if (!(dev->lingoes & 0x10))
		xmlbuf_add(mnt->xml, "unsupported", "");
	x2 = mnt->xml;
	xmlbuf_add(x2, "audio", NULL);
	if (dev->flags & IPOD_DIGAUDIO)
		xmlbuf_add(x2, "digital", "");
	if (dev->flags & 0x1000)
		xmlbuf_add(mnt->xml, "eq", "off");
	if (dev->flags & 0x2000)
		xmlbuf_add(mnt->xml, "sndchk", dev->flags & 0x4000 ? "on" : "off");
	x2 = mnt->xml;
	xmlbuf_add(x2, NULL, NULL);
	if (ipod_display_get_limits(mnt) != 0) {
		xmlbuf_add(x2, "display", NULL);
		for (i = 0; i < mnt->disp.nlimits; i++) {
			xml = mnt->xml;
			xmlbuf_add(xml, "limit", NULL);
			xmlbuf_addf(xml, "type", "%u", mnt->disp.limits[i].format);
			switch (mnt->disp.limits[i].format) {
			case 1:
				xmlbuf_add(mnt->xml, "format", "mono");
				break;
			case 2:
				xmlbuf_add(mnt->xml, "format", "le_rgb565");
				break;
			case 3:
				xmlbuf_add(mnt->xml, "format", "be_rgb565");
				break;
			}
			xmlbuf_addf(xml, "height", "%u", mnt->disp.limits[i].height);
			xmlbuf_addf(xml, "width", "%u", mnt->disp.limits[i].width);
			xmlbuf_add(xml, NULL, NULL);
		}
		xmlbuf_add(mnt->xml, NULL, NULL);
	}
	if (dev->extver > 0x10c && (dev->flags & IPOD_AUTHOK)) {
		pkt.data[0] = 0;
		if (ipod_request(dev, 0x4003c, &pkt, sizeof(pkt), rsp, 0x401) == 0 && rsp[0] == 0) {
			mnt->uuid[3] = rsp[1];
			mnt->uuid[2] = rsp[2];
			mnt->uuid[1] = rsp[3];
			u = mnt->uuid;
			mnt->uuid[0] = rsp[4];
			mnt->uuid[12] = rsp[5];
			mnt->uuid[13] = rsp[6];
			mnt->uuid[14] = rsp[7];
			mnt->uuid[15] = rsp[8];
			u[8] = (u[8] & 0x3f) | 0x80;
			u[6] = (u[6] & 0x0f) | 0x40;
		}
		pkt.data[0] = 1;
		ipod_request(dev, 0x4003c, &pkt, sizeof(pkt), rsp, 0x401);
	}
	xmlbuf_add(mnt->xml, NULL, NULL);
}

static void ipod_unmount(struct ipod_mount *mnt)
{
	struct ipod_dev			*dev;

	dev = mnt->media->dev;
	ipod_mount_event(mnt);
	if (dev->trans->driver->verbose != 0)
		printf("UMOUNT: \n");
	dev->flags = dev->driver->flags;
	dev->genver = dev->extver = dev->dispver = dev->audver = 0;
	dev->options = 0;
	dev->mnt = NULL;
	dev->rx.rd = dev->rx.wr = dev->rx.buf;
	timer_setdev(dev, 300);
}

int ipod_mount_event(struct ipod_mount *mnt)
{
	struct iofs_node		*node;

	node = mnt->node;
	if (!(mnt->media->dev->flags & 0x10000000))
		ipod_control_notify(mnt);
	if (node->waiting < 0)
		notify(node);
	return 0;
}

static int ipod_mount_match(struct ipod_mount *mnt, struct iofs_node *node)
{
	if (node != mnt->node)
		return ENOTSUP;
	return 0;
}

static int ipod_display_background(struct ipod_mount *mnt)
{
	int						err;

	if (mnt->disp._unk00 & 1) {
		if ((err = ipod_display_next(mnt)) != EAGAIN)
			mnt->disp._unk00 &= ~1;
		return err;
	}
	mnt->background = NULL;
	return ESTALE;
}

int ipod_mount(struct ipod_mount *mnt, void *arg, char *options)
{
	struct ipod_pkt			pkt;
	char					*opts;
	struct ipod_dev			*dev;
	struct iofs_driver		*driver;
	char					*v;
	int						i, err;
	unsigned				size;

	dev = mnt->media->dev;
	driver = dev->driver;
	mnt->iosize = 0x200;
	mnt->namemax = 9;
	mnt->blksize = 0x400;
	mnt->frsize = 0x200;
	mnt->stat = ipod_stat_entry;
	mnt->op_e4 = ipod_blkmap;
	mnt->readdir = ipodfs_readdir;
	mnt->op_a4 = ipod_dir_prepare;
	mnt->verify = ipod_verify;
	mnt->unmount = ipod_unmount;
	mnt->op_bc = ipod_mount_match;
	mnt->readlink = ipodfs_readlink;
	mnt->devctl = ipod_devctl;
	mnt->notify = ipod_notify;
	mnt->fsflags |= 0x44;
	mnt->mflags |= 1;
	if (dev->flags & 0x400) {
		mnt->mcache = mnt->mcache >= 0x80000 ? mnt->mcache : 0x80000;
	}
	if ((v = config_value(&dev->config, "default", "mcache")) != NULL)
		mnt->mcache = strtosize(v, NULL, 0, 0x2000000);
	mnt->mcache_on = 1;
	mnt->x834 = driver->x74;
	mnt->retries = driver->retries;
	mnt->timeout = driver->timeout;
	if (options != NULL) {
		if (*options != '\0')
			opts = strcpy(_alloca(strlen(options) + 1), options);
		else
			opts = "";
		while ((err = suboptfs(mnt, NULL, &opts)) == 0)
			return err;
	}
	ipod_command(dev, 0, NULL, 0, 0, NULL, NULL);
	dev->mnt = mnt;
	if (dev->lingoes & 0x10) {
		pkt.data[0] = 1;
		if (ipod_send_general(dev, 0x40026, &pkt, sizeof(pkt)) == 0)
			mnt->pbflags |= 0x100000;
	}
	ipod_info(dev, mnt);
	ipod_play_state(mnt, 1);
	mnt->background = ipod_display_background;
	for (i = 0; i <= 2; i++) {
		if (dev->driver->image[i] != NULL) {
			mnt->disp._unk00 |= 1;
			break;
		}
	}
	if (mnt->disp._unk00 != 0)
		ipod_pulse(dev, 9);
	return 0;
}

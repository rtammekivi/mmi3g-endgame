#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
#include <pthread.h>
#include "ipodfs.h"

__SRCVERSION("driver.c $Rev$");

struct ipod_opts {
	int						verbose;
	unsigned				fileburst;
	unsigned				flags;
	const char				*transport;
	const char				*acp;
	const char				*mount;
	unsigned				rtimeout;
	unsigned				polltimeout;
	const char				*lang;
	const char				*splash[3];
	char					buf[0x100];
};

struct subopt_ctx {
	const char				*name;
	int						active;
	void					*arg;
};

int suboptif(struct subopt_ctx *ctx, char **opts);
void subopthelp(struct subopt_ctx *ctx, char *const *opts, char *const *help, int flags);
unsigned strtosize(const char *str, char **end, unsigned min, unsigned max);

int ipod_notify_mask(const char *s, unsigned *flags)
{
	int						neg;
	unsigned				mask, bit;
	const char				*e;

	neg = 0;
	mask = 0;
	if (s == NULL || *s == '\0')
		return -1;
	if (*s == '!') {
		neg = 1;
		s++;
		mask = 0xf000000;
	} else if (strcmp(s, "all") == 0) {
		s += 3;
		mask = 0xf000000;
	} else if (strcmp(s, "none") == 0)
		s += 4;
	while (*s != '\0') {
		if ((e = strchr(s, ':')) == NULL)
			e = s + strlen(s);
		if (strncmp(s, "shuffle", e - s) == 0)
			bit = 0x1000000;
		else if (strncmp(s, "repeat", e - s) == 0)
			bit = 0x2000000;
		else if (strncmp(s, "eq", e - s) == 0)
			bit = 0x4000000;
		else if (strncmp(s, "sndchk", e - s) == 0)
			bit = 0x8000000;
		else
			return -1;
		if (neg)
			mask &= ~bit;
		else
			mask |= bit;
		s = e;
		if (*s == ':')
			s++;
		else if (*s != '\0')
			return -1;
	}
	*flags = (*flags & 0xf0ffffff) | mask;
	return 0;
}

static char *ipod_drvopts[] = {
	"use",
	"verbose\0?={number}",
	"splash\0?={files}",
	"transport\0?={opt[:opt]}",
	"lang\0?={lang}",
	"mount\0?={path}",
	"fileburst\0?={number}",
	"rtimeout\0?={msec}",
	"polltimeout\0?={msec}",
	"acp\0?={opt[:opt]}",
	"fnames\0?={short|long}",
	"eq\0?={off|ipod}",
	"sndchk\0?={on|off|ipod}",
	"restore\0?={all|none|[!][shuffle|repeat|eq|sndchk}[:{*}]]}",
	"playback\0?",
	"fsopt\0!={opt[:opt]}",
	"audio\0?={devpath}",
	"baud\0?={number}",
	"device\0?={devpath}",
	"serusb",
	"poll\0?={sec}",
	"german\0!",
	"compat",
	NULL
};

static char *ipod_drvhelp[] = {
	"verbose",
	"\tIncrease verbosity.",
	"splash",
	"\tSplash screen images to be displayed on iPod is colon separated.",
	"\tthe first is grey, the second color, the third is bigger color.",
	"\t  ex: splash=/path/gray_icon:/path/colorle_icon:/path/big.icon.",
	"fileburst",
	"\tNumber of files to discover from the iPod at a time (default=16).",
	"mount",
	"\tMount ipod here.",
	"rtimeout",
	"\tSerial device command read timeout in ms (default 1000).",
	"polltimeout",
	"\tTimeout in ms when to do the polling (default 2000 ms).",
	"device",
	"\tDEPRICATED - The serial device",
	"baud",
	"\tDEPRICATED - Set the baud rate",
	"serusb",
	"\tDEPRICATED - Flag for cable type",
	"compat",
	"\tDEPRICATED - Handle devctls in old format",
	NULL
};

static int ipod_drv_options(struct iofs_driver *driver, struct ipod_opts *opts, char *options, void *arg)
{
	struct subopt_ctx		ctx = { .name = driver->module->name, .arg = arg };
	char					*value;
	char					*buf;
	size_t					size;
	char					*device, *baud;
	unsigned				old;
	char					*audio;
	int						err;

	device = NULL;
	baud = NULL;
	old = 0;
	audio = NULL;
	while (options != NULL && *options != '\0') {
		if (ctx.active) {
			if ((err = suboptif(&ctx, &options)) != 0)
				return err;
			continue;
		}
		value = NULL;
		switch (getsubopt(&options, ipod_drvopts, &value)) {
		case 0:
			subopthelp(&ctx, ipod_drvopts, ipod_drvhelp, 0);
			return EL2HLT;
		case 9:
			opts->acp = value;
			break;
		case 1:
			if (value != NULL)
				opts->verbose = strtol(value, NULL, 0);
			else
				opts->verbose++;
			break;
		case 14:
			opts->flags |= 0x300;
			if (value == NULL)
				break;
			if (strcmp(value, "long") == 0)
				opts->flags &= ~0x200;
			else if (strcmp(value, "short") != 0) {
				opts->flags &= ~0x100;
				fs_log(ctx.name, 5, "invalid playback option %s, use \"short\" or \"long\"", value);
			}
			break;
		case 10:
			if (value != NULL && strcmp(value, "long") == 0)
				opts->flags |= 0x400;
			else if (value != NULL && strcmp(value, "short") == 0)
				opts->flags &= ~0x400;
			else
				fs_log(ctx.name, 5, "invalid fnames option %s, use \"short\" or \"long\"", value);
			break;
		case 11:
			if (value != NULL && strcmp(value, "off") == 0)
				opts->flags |= 0x1000;
			else if (value != NULL && strcmp(value, "ipod") == 0)
				opts->flags &= ~0x1000;
			else
				fs_log(ctx.name, 5, "invalid eq option %s, use \"off\" or \"ipod\"", value);
			break;
		case 12:
			if (value != NULL && strcmp(value, "off") == 0)
				opts->flags |= 0x2000;
			else if (value != NULL && strcmp(value, "on") == 0)
				opts->flags |= 0x6000;
			else if (value != NULL && strcmp(value, "ipod") == 0)
				opts->flags &= ~0x2000;
			else
				fs_log(ctx.name, 5, "invalid sndchk option %s, use \"on\", \"off\" or \"ipod\"", value);
			break;
		case 13:
			if (value == NULL || ipod_notify_mask(value, &opts->flags) == -1)
				fs_log(ctx.name, 5, "invalid restore option %s", value != NULL ? value : "");
			break;
		case 18:
			old |= 1;
			device = value;
			break;
		case 17:
			old |= 1;
			baud = value;
			break;
		case 19:
			old |= 3;
			break;
		case 20:
			old |= 5;
			break;
		case 21:
			old |= 9;
			break;
		case 16:
			old |= 1;
			if ((audio = value) == NULL)
				audio = "default";
			break;
		case 22:
			old |= 16;
			opts->flags &= ~0x10000000;
			if (value == NULL || strtol(value, NULL, 0) != 0)
				opts->flags |= 0x10000000;
			break;
		case 3:
			opts->transport = value;
			break;
		case 4:
			opts->lang = value;
			break;
		case 5:
			opts->mount = value;
			break;
		case 2:
			if ((opts->splash[0] = value) == NULL)
				break;
			if ((value = strchr(value, ':')) != NULL) {
				*value++ = '\0';
				opts->splash[1] = value;
				if ((value = strchr(value, ':')) != NULL) {
					*value++ = '\0';
					opts->splash[2] = value;
					if ((value = strchr(value, ':')) != NULL)
						*value++ = '\0';
				}
			} else {
				opts->splash[1] = opts->splash[0];
				opts->splash[0] = NULL;
			}
			break;
		case 7:
			opts->rtimeout = value != NULL ? strtosize(value, NULL, 1000, 0x40000000) : 1000;
			break;
		case 8:
			opts->polltimeout = value != NULL ? strtosize(value, NULL, 1000, 0x40000000) : 2000;
			if (opts->polltimeout <= 49)
				opts->polltimeout *= 1000;
			break;
		case 6:
			opts->fileburst = value != NULL ? strtosize(value, NULL, 0, 0x40000000) : 16;
			break;
		case 15:
			break;
		default:
			if ((err = suboptif(&ctx, &value)) != 0)
				return err;
			break;
		}
	}
	if (old & 1) {
		buf = opts->buf;
		size = sizeof(opts->buf);
		if (opts->transport != NULL || opts->lang != NULL) {
			fs_log(ctx.name, 5, "invalid to mix old and new options");
			return EL2HLT;
		}
		if ((old & 2) && device == NULL)
			device = "serusb*";
		if (device != NULL) {
			opts->transport = buf;
			straddstr("ser:dev=", 0, &buf, &size);
			straddstr(device, 0, &buf, &size);
		}
		if (audio != NULL) {
			if (opts->transport != NULL)
				straddstr(":", 0, &buf, &size);
			else {
				opts->transport = buf;
				straddstr("ser:", 0, &buf, &size);
			}
			straddstr("audio=", 0, &buf, &size);
			straddstr(audio, 0, &buf, &size);
		}
		if (!(old & 4)) {
			if (opts->transport != NULL)
				straddstr(":", 0, &buf, &size);
			else {
				opts->transport = buf;
				straddstr("ser:", 0, &buf, &size);
			}
			straddstr("nopoll", 0, &buf, &size);
		}
		if (baud != NULL) {
			if (opts->transport != NULL)
				straddstr(":", 0, &buf, &size);
			else {
				opts->transport = buf;
				straddstr("ser:", 0, &buf, &size);
			}
			straddstr("baud=", 0, &buf, &size);
			straddstr(baud, 0, &buf, &size);
		}
		if (old & 8)
			opts->lang = "de_DE";
		if (!(old & 16))
			opts->flags |= 0x10000000;
		if (opts->verbose > 0) {
			if ((opts->flags & 0x10000000) && !(old & 16))
				fs_log(ctx.name, 5, "Added compatiblity option \"%s\"", ipod_drvopts[22]);
			if (opts->transport != NULL)
				fs_log(ctx.name, 5, "Changed depricated options to \"%s=%s\"", ipod_drvopts[3], opts->transport);
			if (opts->lang != NULL)
				fs_log(ctx.name, 5, "Changed depricated options to \"%s=%s\"", ipod_drvopts[4], opts->lang);
		}
	}
	if ((opts->flags & 0x10000400) == 0x10000000) {
		if (opts->verbose > 0)
			fs_log(ctx.name, 5, "Added compatiblity option \"%s=long\"", ipod_drvopts[10]);
		opts->flags |= 0x400;
	}
	return 0;
}

void *device_alloc(struct iofs_driver *driver, int size);
void *iface_find(struct iofs_driver *driver, const char *type, const char *name);

void *ipod_transport_find(struct iofs_driver *driver, const char *name)
{
	char					*buf;

	buf = alloca(strlen(name) + 6);
	strcpy(buf, name);
	strcat(buf, "_ipod");
	return iface_find(driver, "ipod_transport", buf);
}

void *ipod_acp_find(struct iofs_driver *driver, const char *name)
{
	char					*buf;

	buf = alloca(strlen(name) + 6);
	strcpy(buf, name);
	strcat(buf, "_ipod");
	return iface_find(driver, "ipod_acp", buf);
}

struct ipod_dev *ipod_device_add(struct ipod_transport *trans, void *handle)
{
	struct iofs_driver		*driver = trans->driver;
	struct ipod_dev			*dev;

	if ((dev = device_alloc(driver, 0)) == NULL)
		return NULL;
	dev->trans = trans;
	dev->handle = handle;
	dev->flags |= driver->flags;
	dev->profile = driver->profile != NULL ? strdup(driver->profile) : NULL;
	dev->config = driver->config;
	dev->rx.buf = malloc(0x400);
	dev->rx.end = dev->rx.buf + 0x400;
	dev->dflags |= 4;
	dev->blksize = 0x1000;
	dev->type = trans->module->name;
	dev->name = driver->module->name;
	dev->module = driver->module->name;
	dev->type = "media";
	return dev;
}

static char *ipod_split_opts(char *name)
{
	char					*opts, *p;

	if ((opts = strchr(name, ':')) != NULL) {
		*opts++ = '\0';
		p = opts;
		while ((p = strchr(p, ':')) != NULL)
			*p = ',';
	} else
		opts = "";
	return opts;
}

void config_init(struct iofs_driver *driver);
int config_load(struct iofs_driver *driver, const char *path);
char *config_value(struct config *cfg, const char *section, const char *key);
int acp_init(struct ipod_acp *acp, const char *opts);

static int ipod_drv_init(struct iofs_driver *driver, void *unused, char *options)
{
	struct ipod_opts		opts;
	void					*globals;
	char					*v, *o;
	struct ipod_acp			*acp;
	struct ipod_transport	*trans;
	int						i, err;

	memset(&opts, 0, sizeof(opts));
	globals = driver->globals;
	if (driver->config.data == NULL) {
		config_init(driver);
		config_load(driver, "/etc/ipod.cfg");
	}
	opts.mount = "/fs/ipod%#";
	if ((v = config_value(&driver->config, "default", "mount")) != NULL)
		opts.mount = v;
	if ((v = config_value(&driver->config, "default", "fnames")) != NULL && strcmp(v, "long") == 0)
		opts.flags |= 0x400;
	if ((v = config_value(&driver->config, "default", "eq")) != NULL && strcmp(v, "off") == 0)
		opts.flags |= 0x1000;
	if ((v = config_value(&driver->config, "default", "sndchk")) != NULL) {
		if (strcmp(v, "on") == 0)
			opts.flags |= 0x6000;
		if (strcmp(v, "off") == 0)
			opts.flags |= 0x2000;
	}
	if ((v = config_value(&driver->config, "default", "restore")) == NULL)
		v = "all";
	ipod_notify_mask(v, &opts.flags);
	if (options != NULL && *options != '\0')
		options = strcpy(_alloca(strlen(options) + 1), options);
	else
		options = "";
	if ((err = ipod_drv_options(driver, &opts, options, NULL)) != 0)
		return err;
	driver->verbose = opts.verbose;
	driver->flags = opts.flags;
	if (opts.lang != NULL) {
		if (driver->profile != NULL)
			free((void *)driver->profile);
		driver->profile = strdup(opts.lang);
	}
	if (opts.fileburst != 0)
		driver->x74 = opts.fileburst;
	if (opts.polltimeout != 0)
		driver->retries = opts.polltimeout;
	if (opts.rtimeout != 0)
		driver->timeout = opts.rtimeout;
	for (i = 0; i <= 2; i++) {
		if (opts.splash[i] != NULL) {
			for (i = 0; i <= 2; i++) {
				if (driver->image[i] != NULL) {
					free((void *)driver->image[i]);
					driver->image[i] = NULL;
				}
				if (opts.splash[i] != NULL && *opts.splash[i] != '\0')
					driver->image[i] = strdup(opts.splash[i]);
			}
			break;
		}
	}
	if (opts.transport == NULL)
		opts.transport = "ser";
	if (opts.acp != NULL && driver->acp == NULL) {
		o = ipod_split_opts((char *)opts.acp);
		if ((acp = ipod_acp_find(globals, opts.acp)) != NULL) {
			acp->driver = driver;
			if ((err = acp_init(acp, o)) != 0)
				return err;
			driver->acp = acp;
		} else
			return ELIBACC;
	}
	o = ipod_split_opts((char *)opts.transport);
	if ((trans = ipod_transport_find(globals, opts.transport)) != NULL) {
		trans->driver = driver;
		if ((err = trans->mount(trans, opts.mount, o)) != 0)
			return err;
	} else
		return ELIBACC;
	return 0;
}

void acp_xml(struct iofs_driver *driver, struct ipod_info *info);

static int ipod_dev_reset(struct ipod_dev *dev)
{
	if (dev->trans->reset != NULL)
		return dev->trans->reset(dev);
	if (dev->profile != NULL) {
		free(dev->profile);
		dev->profile = NULL;
	}
	dev->flags = dev->driver->flags;
	dev->genver = dev->extver = dev->dispver = dev->audver = 0;
	return 0;
}

static unsigned ipod_drv_caps(void)
{
	return 0x80000001;
}

static void ipod_dev_info(struct ipod_dev *dev, struct ipod_info *info)
{
	struct ipod_transport	*trans;

	xmlbuf_add(info->xml, "catagory", "media");
	if ((trans = dev->trans) != NULL) {
		xmlbuf_add(info->xml, "transport", NULL);
		xmlbuf_add(info->xml, "type", trans->module->name);
		if (trans->info != NULL)
			trans->info(dev, info);
		xmlbuf_add(info->xml, NULL, NULL);
	}
	acp_xml(dev->driver, info);
	if (dev->audio != NULL) {
		xmlbuf_add(info->xml, "streamoutput", NULL);
		xmlbuf_add(info->xml, "audio", dev->audio);
		xmlbuf_add(info->xml, NULL, NULL);
	}
}

int ipod_mount(struct ipod_mount *mnt, void *arg, char *options);
unsigned ipod_dev_timer(struct ipod_dev *dev);

static struct iofs_fsys ipod_fsys = {
	"fsys",
	{ NULL },
	sizeof(struct ipod_mount),
	0x128,
	0x450,
	{ NULL },
	1,
	ipod_mount,
};

static struct iofs_driver ipod_driver = {
	"drvr",
	.devsize = 0x118,
	.init = ipod_drv_init,
	.caps = ipod_drv_caps,
	.timer = ipod_dev_timer,
	.info = ipod_dev_info,
	.reset = ipod_dev_reset,
	.retries = 2000,
	.timeout = 1000,
	.x74 = 0x10,
};

static const struct iofs_type ipod_types[] = {
	{ "=Sglobals", 0x584 },
	{ "=Shier_dir", 0x10 },
	{ "=Spathnode", 0x14 },
	{ "=Scachenode", 0x38 },
	{ "=Sfsys", 0x30 },
	{ "=Sfsocb", 0x18 },
	{ "=Sfsinode", 0x46 },
	{ "=Sfsattr", 0xe8 },
	{ "=Sfsmount", 0x7f0 },
	{ "=Sblkfsattr", 0x190 },
	{ "=Sdriver", 0x44 },
	{ "=Sdevice", 0x3c },
	{ "=Sipodmount", sizeof(struct ipod_mount) },
	{ "=Sipodattr", 0x128 },
	{ "=Sipodinode", 0x450 },
	{ "=Sipoddevice", 0x118 },
	{ "=Sipoddriver", sizeof(struct iofs_driver) },
	{ "=Itransport_ver", 1 },
	{ "=Stransport", sizeof(struct ipod_transport) },
	{ "=Iacp_ver", 1 },
	{ "=Sauthcoproc", sizeof(struct ipod_acp) },
	{ NULL, 0 },
};

struct iofs_module iofs_module = {
	"ipod",
	0x100,
	ipod_types,
	{ NULL },
	&ipod_driver,
	&ipod_fsys,
};

struct ipod_bmap {
	unsigned				start;
	unsigned				count;
	unsigned				flags;
};

int ipod_blkmap(struct ipod_mount *mnt, struct iofs_node *node, unsigned blk, struct ipod_bmap *map)
{
	map->start = 0;
	map->flags = 0;
	map->count = (node->size + 511) >> 9;
	if (blk >= map->count)
		map->count = 0;
	return 0;
}

int ipod_control_open(struct ipod_mount *mnt, struct iofs_node *a, struct iofs_entry *ent);
char *ipod_menu_attr(struct ipod_mount *mnt, const char *menu, const char *name);
void *ipod_menu_item(struct iofs_dir *dir, unsigned idx, unsigned *count);

void ipod_dir_prepare(struct ipod_mount *mnt, struct iofs_dir *dir, struct iofs_entry *ent)
{
	char					*v, *jend, *cend;

	if (ipod_control_open(mnt, (struct iofs_node *)dir, ent) == 0) {
		if (dir->attr == 4)
			dir->count = -1;
		return;
	}
	if (ent == NULL)
		return;
	dir->dynamic = NULL;
	dir->count = 0;
	dir->hierarchy = -1;
	dir->category = 0;
	dir->subcat = -1;
	dir->first = 0;
	dir->jump[0] = 0;
	dir->jump[1] = -1;
	dir->jump[2] = -1;
	dir->dflags = 0;
	if ((dir->menu = ent->menu) != NULL) {
		if ((dir->dynamic = ipod_menu_attr(mnt, dir->menu, "select")) != NULL && strcmp(dir->dynamic, "playback") == 0) {
			dir->dynamic = NULL;
			dir->dflags |= 2;
		}
		if ((v = ipod_menu_attr(mnt, dir->menu, "meta")) != NULL) {
			if (strcmp(v, "title") == 0)
				dir->meta = 5;
			else if (strcmp(v, "album") == 0)
				dir->meta = 3;
			else if (strcmp(v, "artist") == 0)
				dir->meta = 2;
			else if (strcmp(v, "genre") == 0)
				dir->meta = 4;
			else if (strcmp(v, "composer") == 0)
				dir->meta = 6;
			else if (0)
				printf("Unknown Meta Type %s\n", v);
		}
		if ((v = ipod_menu_attr(mnt, dir->menu, "hierarchy")) != NULL)
			dir->hierarchy = strtol(v, NULL, 10);
		if ((v = ipod_menu_attr(mnt, dir->menu, "skip")) != NULL)
			dir->first = strtol(v, NULL, 10);
		if ((v = ipod_menu_attr(mnt, dir->menu, "jump")) != NULL) {
			dir->jump[0] = strtol(v, &jend, 10);
			if (*jend++ == ',') {
				dir->jump[1] = strtol(jend, &jend, 10);
				if (*jend++ == ',')
					dir->jump[2] = strtol(jend, &jend, 10);
			}
		}
		if ((v = ipod_menu_attr(mnt, dir->menu, "category")) != NULL) {
			dir->count = -1;
			dir->category = strtol(v, &cend, 10);
			if (*cend == ',' && isdigit(cend[1]))
				dir->subcat = strtol(++cend, &cend, 10);
			if (strncmp(cend, ",hide", 5) == 0) {
				dir->dflags |= 1;
				cend += 6;
			}
		}
	}
	ipod_menu_item(dir, -1, &dir->nstatic);
}

int copyuri(char *dst, int size, const char *src, const char *reserved);
int ipod_send_general(struct ipod_dev *dev, unsigned cmd, void *pkt, int len);
int ipod_simple(struct ipod_dev *dev, unsigned cmd);
int ipod_request(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, void *rsp, int rsplen);

int ipod_fmtname(char *buf, int size, const char *name, int idx)
{
	char					*p;
	int						n;

	p = buf;
	if (idx != -1)
		size -= 12;
	if (*name == '\0' && (size -= 3) > 0) {
		*p++ = '%';
		*p++ = '0';
		*p++ = '0';
	}
	if (*name == '.' && (size -= 3) > 0) {
		*p++ = '%';
		*p++ = '2';
		*p++ = 'E';
		name++;
	}
	if (size <= 0)
		return -1;
	if ((n = copyuri(p, size, name, "/~")) >= size) {
		if (idx == -1)
			return -1;
		n = size - 1;
	}
	if (idx != -1)
		n += sprintf(p + n, "~%u", idx);
	return p - buf + n;
}

static int ipod_db_reset(struct iofs_dir *dir, struct ipod_dev *dev, int hier)
{
	struct ipod_pkt			pkt;
	int						err;

	if ((dev->flags & 0x80) || hier != 1) {
		pkt.data[0] = hier;
		if ((err = ipod_send_general(dev, 0x4003b, &pkt, sizeof(pkt))) == 0)
			dev->flags |= 0x80;
	} else
		err = ipod_simple(dev, 0x40016);
	return err;
}

static int ipod_db_select(struct iofs_dir *dir, struct ipod_dev *dev, int cat, int idx, int sort)
{
	struct ipod_pkt			pkt;

	if (sort < 0 || dev->extver <= 0x100) {
		pkt.data[0] = cat;
		UNALIGNED_PUT32(&pkt.data[1], IPOD_BE32(idx));
		return ipod_send_general(dev, 0x40017, &pkt, sizeof(pkt));
	}
	pkt.data[0] = cat;
	UNALIGNED_PUT32(&pkt.data[1], IPOD_BE32(idx));
	pkt.data[5] = sort;
	return ipod_send_general(dev, 0x40038, &pkt, sizeof(pkt));
}

static int ipod_db_count(struct iofs_dir *dir, struct ipod_dev *dev, int cat)
{
	struct ipod_pkt			pkt;
	uint32_t				rsp[8];
	unsigned				n;
	int						err;

	pkt.data[0] = cat;
	if ((err = ipod_request(dev, 0x40018, &pkt, sizeof(pkt), rsp, sizeof(rsp))) != 0) {
		errno = err;
		return -1;
	}
	n = IPOD_BE32(rsp[0]);
	if (n > dir->mnt->menuid)
		n = 0;
	return n;
}

int ipod_db_sync(struct iofs_dir *dir)
{
	struct iofs_dir			*top;
	struct ipod_mount		*mnt;
	struct ipod_dev			*dev;
	int						err, n, i;
	unsigned				cnt;

	mnt = dir->mnt;
	dev = mnt->media->dev;
	err = 0;
	if (dir->attr == 4)
		return 0;
	top = dir;
	n = 0;
	if (dir != NULL && dir->attr != mnt->dbsel) {
		do {
			if (dir->parent != NULL) {
				dir->parent->owner = pthread_self();
				dir->parent->lockcnt++;
			}
			dir = dir->parent;
			n++;
			if (dir == NULL)
				break;
		} while (dir->attr != mnt->dbsel);
	}
	if (n == 0 && dir->count == -1) {
		if ((dir->count = ipod_db_count(dir, dev, dir->category)) == -1) {
			dir->count = 0;
			mnt->dbsel = 0;
			return errno;
		}
	}
	while (n-- != 0) {
		int						cat, sub, idx;

		cat = 0;
		sub = -1;
		idx = -1;
		for (dir = top, i = n; i-- != 0; )
			dir = dir->parent;
		if (dir->parent != NULL) {
			cat = dir->parent->category;
			sub = dir->parent->subcat;
			idx = dir->index - dir->parent->nstatic;
			dir->parent->lockcnt--;
		}
		dir->count = 0;
		if (err != 0)
			continue;
		if (dir->hierarchy >= 0 && (err = ipod_db_reset(dir, dev, dir->hierarchy)) != 0)
			continue;
		if (dir->jump[0] > 0 && dir->jump[1] >= 0) {
			if ((cnt = ipod_db_count(dir, dev, dir->jump[0])) == -1) {
				err = errno;
				continue;
			}
			if (dir->jump[1] < cnt && (err = ipod_db_select(dir, dev, dir->jump[0], dir->jump[1], dir->jump[2])) != 0)
				continue;
		}
		if (err == 0 && dir->category > 0) {
			if (cat > 0 && idx >= 0 && (err = ipod_db_select(dir, dev, cat, idx, sub)) != 0)
				continue;
			if ((dir->count = ipod_db_count(dir, dev, dir->category)) == -1) {
				err = errno;
				dir->count = 0;
			}
		}
	}
	mnt->dbsel = err != 0 ? 0 : dir->attr;
	return err;
}

struct ipod_listctx {
	int						(*cb)(struct iofs_dir *dir, void *arg, int idx, const char *name, int len);
	struct iofs_dir			*dir;
	void					*arg;
	unsigned				next;
	unsigned				end;
};

static int ipod_list_entry(void *arg, int status, unsigned char *data, unsigned len)
{
	struct ipod_listctx		*ctx = arg;
	unsigned				idx;
	int						err;

	if (status != -1 || len <= 4 || data[len - 1] != '\0')
		return EINVAL;
	idx = IPOD_BE32(UNALIGNED_RET32(data));
	if (idx == ctx->next) {
		ctx->next = idx + 1;
		if ((err = ctx->cb(ctx->dir, ctx->arg, idx, data + 4, len - 5)) != 0)
			return err;
	}
	return idx == ctx->end ? 0 : EAGAIN;
}

int ipod_command(struct ipod_dev *dev, unsigned cmd, void *pkt, int len, unsigned rsp,
  int (*handler)(void *arg, int status, unsigned char *data, int len), void *arg);

int ipod_menu_list(struct iofs_dir *dir, unsigned pos, unsigned n, int (*cb)(struct iofs_dir *dir, void *arg, int idx, const char *name, int len), void *arg)
{
	struct ipod_pkt			pkt;
	struct ipod_listctx		ctx;
	struct ipod_dev			*dev;
	int						retry, err;

	dev = dir->mnt->media->dev;
	retry = 0;
	ipod_db_sync(dir);
	if (pos + n > dir->count) {
		if (pos > dir->count)
			return ENOENT;
		n = dir->count - pos;
	}
	ctx.cb = cb;
	ctx.dir = dir;
	ctx.arg = arg;
	ctx.next = pos;
	ctx.end = pos + n - 1;
	while (ctx.next <= ctx.end) {
		pkt.data[0] = dir->category;
		UNALIGNED_PUT32(&pkt.data[1], IPOD_BE32(ctx.next));
		UNALIGNED_PUT32(&pkt.data[5], IPOD_BE32(ctx.end - ctx.next + 1));
		err = ipod_command(dev, 0x4001a, &pkt, sizeof(pkt), 0x4001b,
		  (int (*)(void *, int, unsigned char *, int))ipod_list_entry, &ctx);
		if ((err != ETIMEDOUT || ++retry > 4) && err != 0)
			return err;
	}
	return 0;
}

struct ipod_namereq {
	int						key;
	char					*buf;
	size_t					size;
	int						fmt;
};

struct ipod_namectx {
	struct iofs_dir			*dir;
	struct ipod_namereq		*req;
	int						idx;
};

void mcache_set(struct ipod_mount *h, int key, int type, const void *data, int len);
int mcache_get(struct ipod_mount *h, int key, int type, void **data, int *len);

static int ipod_name_entry(struct iofs_dir *dir, void *arg, int idx, const char *name, int len)
{
	struct ipod_namereq		*req = arg;
	char					*p;
	size_t					size;

	if (req->key != 0) {
		struct ipod_mount		*mnt = dir->mnt;

		mcache_set(mnt, req->key, 16, name, len + 1);
	}
	if (req->fmt)
		req->size = ipod_fmtname(req->buf, req->size, name, (dir->dflags & 1) ? -1 : idx);
	else {
		size = req->size;
		p = req->buf;
		req->size = straddstr(name, len, &p, &size);
	}
	return 0;
}

static int ipod_name_rsp(void *arg, int status, unsigned char *data, int len)
{
	struct ipod_namectx		*c = arg;

	return ipod_name_entry(c->dir, c->req, c->idx, data, len);
}

int ipod_menu_getname(struct iofs_dir *dir, int key, unsigned idx, char *buf, size_t size, int fmt)
{
	struct ipod_namereq		req;
	struct ipod_pkt			pkt;
	struct ipod_mount		*mnt;
	void					*data;
	int						len, err;

	mnt = dir->mnt;
	if (fmt) {
		if (dir->attr == 4) {
			if (mnt->media->dev->flags & 0x200)
				return ipod_fmtname(buf, size, "song", idx);
		} else if (!(mnt->media->dev->flags & 0x400) && !(dir->dflags & 1))
			return ipod_fmtname(buf, size, "item", idx);
	}
	req.key = key;
	req.buf = buf;
	req.size = size;
	req.fmt = fmt;
	if (key != 0 && mcache_get(mnt, key, 16, &data, &len) == 0) {
		req.key = 0;
		ipod_name_entry(dir, &req, idx, data, len - 1);
		return req.size;
	}
	if (dir->attr == 4) {
		struct ipod_namectx		c = { dir, &req, idx };
		struct ipod_dev			*dev = mnt->media->dev;

		UNALIGNED_PUT32(&pkt.data[0], IPOD_BE32(idx));
		if ((err = ipod_command(dev, 0x40020, &pkt, sizeof(pkt), 0x40021, ipod_name_rsp, &c)) == 0)
			return req.size;
		errno = err;
		return -1;
	}
	if ((err = ipod_menu_list(dir, idx, 1, ipod_name_entry, &req)) != 0) {
		errno = err;
		return -1;
	}
	return req.size;
}

int ipod_node_name(struct iofs_dir *node, int meta, char *buf, size_t size)
{
	struct iofs_dir			*p;

	for (p = node->parent; p != NULL; node = p, p = p->parent) {
		if (p->meta == meta) {
			if (node->index < p->nstatic) {
				if (p->count == 1)
					return ipod_menu_getname(p, node->attr, 0, buf, size, 0);
				break;
			}
			return ipod_menu_getname(p, node->attr, node->index - p->nstatic, buf, size, 0);
		}
	}
	errno = ENOTSUP;
	return -1;
}

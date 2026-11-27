#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <share.h>
#include <dirent.h>
#include <fnmatch.h>
#include <termios.h>
#include <alloca.h>
#include <devctl.h>
#include <sys/stat.h>
#include <sys/iomgr.h>
#include <sys/dcmd_chr.h>
#include <sys/netmgr.h>
#include <sys/procmgr.h>
#include "ipod.h"

__SRCVERSION("ser_ipod.c $Rev$");

#define MODULE				"ipod-ser"

#define SER_NOPOLL			0x01
#define SER_DETECT			0x02
#define SER_NOREADLOOP		0x04

struct ser_cfg {
	struct ser_cfg			*next;
	char					*devpat;
	char					*name;
	int						baud_lo;
	int						baud_hi;
	unsigned				flags;
	char					*audio;
	struct ipod_dev			*dev;
};

struct ser_ipod {
	struct ser_ipod			*next;
	struct ser_cfg			*cfg;
	struct ipod_dev			*dev;
	int						fd;
	int						fd2;
	int						baud;
	unsigned				wtime;
	unsigned				wdelay;
	unsigned				flags;
	int						_reserved;
};

struct ser_opts {
	char					*dev;
	char					*audio;
	unsigned				flags;
	int						baud_lo;
	int						baud_hi;
};

struct ser_trans {
	struct ipod_transport	trans;
	int						code;
	struct ser_cfg			*cfgs;
	struct ser_ipod			*devs;
	int						_reserved;
};

struct ipod_info {
	char					_pad0[0x80];
	char					xml[1];
};

static int ser_baud(struct ser_ipod *ser, int baud)
{
	struct termios			t;

	if (ser->baud != baud && ser->dev->trans->driver->verbose > 4)
		printf("SER_BAUD: baud=%ld to %ld\n", ser->baud, baud);
	tcgetattr(ser->fd, &t);
	cfsetispeed(&t, baud);
	cfsetospeed(&t, baud);
	tcsetattr(ser->fd, TCSADRAIN, &t);
	ser->baud = baud;
	return 0;
}

static int ser_newbaud(struct ipod_dev *dev)
{
	struct ser_ipod			*ser = dev->priv;
	struct ser_cfg			*cfg = ser->cfg;
	int						changed = 0;

	if (dev->proto_major > 0xff || dev->proto_minor > 0x104) {
		if (ser->baud <= cfg->baud_lo && cfg->baud_lo != cfg->baud_hi) {
			ser_baud(ser, cfg->baud_hi);
			changed = 1;
		}
	} else if (ser->baud > 19200) {
		ser_baud(ser, cfg->baud_lo);
		changed = 1;
	}
	return changed;
}

static int ser_open(struct ipod_dev *dev)
{
	struct ser_ipod			*ser = dev->priv;
	unsigned char			c = 0xff;

	ser_newbaud(dev);
	write(ser->fd, &c, 1);
	delay(80);
	write(ser->fd, &c, 1);
	delay(20);
	return 0;
}

static int ser_write(struct ipod_dev *dev, const void *buf, unsigned len)
{
	struct ser_ipod			*ser = dev->priv;
	unsigned char			c = 0xff;
	int						changed, n;

	changed = ser_newbaud(dev);
	write(ser->fd, &c, 1);
	if (changed) {
		delay(80);
		write(ser->fd, &c, 1);
	}
	if (!(ser->flags & SER_NOREADLOOP))
		ser->wdelay = (len + 1) * 10000 / ser->baud;
	n = write(ser->fd, buf, len);
	if (!(ser->flags & SER_NOREADLOOP) && ser->wdelay != 0)
		ser->wtime = systime_ms();
	return n;
}

static int ser_read(struct ipod_dev *dev, void *buf, unsigned len, int timeout, int min)
{
	struct ser_ipod			*ser = dev->priv;
	unsigned				start, elapsed;
	int						n;

	if (timeout != 0) {
		tcdrain(ser->fd);
		if (!(ser->flags & SER_NOREADLOOP)) {
			start = systime_ms();
			if (ser->wdelay != 0 && (elapsed = start - ser->wtime) < ser->wdelay)
				timeout += ser->wdelay - elapsed;
			do {
				n = readcond(ser->fd, buf, len, min, ser->baud >= 19200 ? 1 : 2, (timeout + 99) / 100);
			} while (n == 0 && systime_ms() - start < timeout);
		} else {
			n = readcond(ser->fd, buf, len, min, ser->baud >= 19200 ? 1 : 2, (timeout + 99) / 100);
		}
	} else {
		n = readcond(ser->fd, buf, len, 0, 0, 0);
	}
	if (n > 0)
		timer_setdev(dev, 2000);
	return n;
}

static int ser_status(struct ipod_dev *dev)
{
	struct ser_ipod			*ser = dev->priv;
	struct stat				st;
	int						r;

	if (dev->trans->driver->verbose > 6)
		printf("SER_VERIFY: fd=%d\n", ser->fd);
	if (ser->fd != -1 && (r = fstat(ser->fd, &st)) == -1) {
		close(ser->fd2);
		close(ser->fd);
		ser->fd = ser->fd2 = r;
		if (dev->trans->driver->verbose > 6)
			printf("SER_VERIFY: destroy\n");
	}
	if (ser->fd == -1)
		return EBADF;
	if ((ser->flags & (SER_NOPOLL | SER_DETECT)) == SER_NOPOLL)
		return ENOSYS;
	if (dev->trans->driver->verbose > 6 && (ser->flags & SER_DETECT))
		printf("SER_VERIFY: detect\n");
	ser->flags &= ~SER_DETECT;
	return EOK;
}

static int ser_detect(struct ser_ipod *ser)
{
	struct ipod_dev			*dev = ser->dev;
	struct ser_trans		*trans = (struct ser_trans *)dev->trans;
	struct sigevent			ev;
	int						r;

	if (trans->trans.driver->verbose > 6)
		printf("SER_DETECT: fd=%d fd2=%d\n", ser->fd, ser->fd2);
	timer_setdev(dev, ipod_dev_timer(dev));
	if (ser->fd2 != -1) {
		SIGEV_PULSE_INIT(&ev, dev->driver->globals->coid, -1, trans->code, ser->fd2);
		if ((r = ionotify(ser->fd2, _NOTIFY_ACTION_POLLARM, _NOTIFY_COND_OBAND, &ev)) == -1 && errno == EBADF) {
			close(ser->fd2);
			close(ser->fd);
			ser->fd = ser->fd2 = r;
			device_destroy(dev);
		}
	}
	return 0;
}

static int ser_input(struct ser_ipod *ser)
{
	struct ipod_dev			*dev = ser->dev;
	struct ser_trans		*trans = (struct ser_trans *)dev->trans;
	struct sigevent			ev;
	int						r;

	if (trans->trans.driver->verbose > 6)
		printf("SER_INPUT: fd=%d\n", ser->fd);
	if (dev->notify != NULL)
		ipod_notify(dev->notify);
	if (ser->fd != -1) {
		SIGEV_PULSE_INIT(&ev, dev->driver->globals->coid, -1, trans->code, ser->fd);
		if ((r = ionotify(ser->fd, _NOTIFY_ACTION_TRANARM, _NOTIFY_COND_INPUT, &ev)) == -1 && errno == EBADF) {
			close(ser->fd2);
			close(ser->fd);
			ser->fd = ser->fd2 = r;
			device_destroy(dev);
		}
	}
	return 0;
}

static int ser_try(struct ser_trans *trans, char *path, int single, struct ser_cfg *cfg)
{
	struct stat				st;
	struct termios			t;
	struct ser_ipod			*ser;
	struct ipod_dev			*dev;
	int						fd;

	if (trans->trans.driver->verbose > 6)
		printf("SER_TRY_DEV: checking \"%s\"\n", path);
	if ((fd = sopen(path, O_RDWR | O_NOCTTY, SH_DENYWR)) == -1)
		return -1;
	if (fstat(fd, &st) == -1 || !S_ISCHR(st.st_mode) || devctl(fd, DCMD_CHR_ISATTY, NULL, 0, NULL) != EOK
		|| tcgetattr(fd, &t) == -1) {
		close(fd);
		return -1;
	}
	cfmakeraw(&t);
	t.c_cflag &= ~(IHFLOW | OHFLOW | CLOCAL);
	cfsetispeed(&t, cfg->baud_lo);
	cfsetospeed(&t, cfg->baud_lo);
	if (tcflush(fd, TCIOFLUSH) == -1) {
		close(fd);
		return -1;
	}
	if (tcsetattr(fd, TCSANOW, &t) == -1) {
		close(fd);
		return -1;
	}
	if ((ser = calloc(1, sizeof *ser)) == NULL) {
		close(fd);
		return -1;
	}
	ser->fd = fd;
	if ((ser->fd2 = dup(fd)) == -1) {
		close(fd);
		return -1;
	}
	ser->baud = cfg->baud_lo;
	ser->cfg = cfg;
	ser->flags = cfg->flags;
	if ((dev = ipod_device_add(&trans->trans, ser)) == NULL) {
		close(ser->fd2);
		free(ser);
		close(fd);
		return -1;
	}
	if (dev->trans->driver->verbose > 6)
		printf("SER_TRY_DEV: found \"%s\"\n", path);
	dev->name = cfg->name;
	dev->transport = "file";
	dev->id = trans->trans.globals->unit->id & 0x3ff;
	dev->iface = ser->fd;
	ser->dev = dev;
	ser->next = trans->devs;
	trans->devs = ser;
	if (single) {
		cfg->dev = dev;
		dev->audio = cfg->audio;
	}
	ser_input(ser);
	ser_detect(ser);
	return 0;
}

static int ser_scan(struct ser_trans *trans, struct ser_cfg *cfg)
{
	DIR						*dir;
	char					*name, *path, *end;
	int						skip;
	unsigned				maxlen;
	struct dirent			*ent;

	skip = cfg->devpat[0] == '/' ? 1 : 6;
	if ((name = strrchr(cfg->devpat, '/')) != NULL) {
		name++;
		skip += name - cfg->devpat;
	} else {
		name = cfg->devpat;
	}
	maxlen = strlen(name) * 2 > 32 ? strlen(name) * 2 : 32;
	path = alloca(skip + maxlen);
	strcpy(path, cfg->devpat[0] == '/' ? "" : "/dev/");
	strncat(path, cfg->devpat, name - cfg->devpat);
	if ((dir = opendir(path)) == NULL)
		return -1;
	end = path + strlen(path);
	if (*name != '\0' && strchr(name, '?') == NULL && strchr(name, '*') == NULL && strchr(name, '[') == NULL) {
		strcpy(end, name);
		ser_try(trans, path, 1, cfg);
	} else {
		while ((ent = readdir(dir)) != NULL) {
			if (strlen(ent->d_name) < maxlen && (*name == '\0' || fnmatch(name, ent->d_name, FNM_PERIOD | FNM_NOESCAPE) == 0)) {
				strcpy(end, ent->d_name);
				if (*name != '\0' || strncmp(path, "/dev/tty", 8) != 0)
					ser_try(trans, path, 0, cfg);
			}
		}
	}
	closedir(dir);
	return 0;
}

static int ser_parse_baud(char *str, char **end, int *baud)
{
	int						warn = 0;
	long					b;

	switch (b = strtol(str, end, 10)) {
	case 57600:
		*baud = 57600;
		break;
	case 38400:
		*baud = 38400;
		warn = 1;
		break;
	case 19200:
		*baud = 19200;
		break;
	case 9600:
		*baud = 9600;
		warn = 1;
		break;
	default:
		fs_log(MODULE, 5, "%ld baud is unsupported, ipods support 19200 and 57600", b);
		return EINVAL;
	}
	if (warn)
		fs_log(MODULE, 5, "using baud of %ld but it is not supported on newer ipods", b);
	return EOK;
}

static int ser_options(struct iofs_driver *drv, struct ser_opts *opts, char *options)
{
	static char				*optv[] = { "use", "dev", "baud", "nopoll", "audio", "noreadloop", NULL };
	char					*value;
	int						t;

	while ((t = getsubopt(&options, optv, &value)) != -1) {
		switch (t) {
		case 0:
			fs_log(MODULE, 5, "options: use:dev=device_patern:nopoll:audio=audio_URI:noreadloop");
			return EL2HLT;
		case 1:
			opts->dev = value;
			break;
		case 4:
			opts->audio = value;
			break;
		case 2:
			if (value != NULL && ser_parse_baud(value, &value, &opts->baud_lo) == EOK) {
				opts->baud_hi = opts->baud_lo;
				if (*value++ == '-')
					ser_parse_baud(value, &value, &opts->baud_hi);
				if (opts->baud_hi < opts->baud_lo) {
					int						tmp = opts->baud_lo;

					opts->baud_lo = opts->baud_hi;
					opts->baud_hi = tmp;
				}
			}
			break;
		case 3:
			opts->flags |= SER_NOPOLL;
			break;
		case 5:
			opts->flags |= SER_NOREADLOOP;
			break;
		default:
			return EINVAL;
		}
	}
	return EOK;
}

static int ser_pulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
	struct ser_trans		*trans = handle;
	int						value = ctp->msg->pulse.value.sival_int;
	struct ser_cfg			*cfg;
	struct ser_ipod			*ser;

	if (trans->trans.driver->verbose > 6)
		printf("SER_EVENT: value=%d\n", value);
	if (value == -1) {
		for (cfg = trans->cfgs; cfg != NULL; cfg = cfg->next)
			ser_scan(trans, cfg);
	} else {
		for (ser = trans->devs; ser != NULL; ser = ser->next) {
			if (ser->fd == value)
				ser_input(ser);
			if (ser->fd2 == value) {
				ser->flags |= SER_DETECT;
				ser_detect(ser);
				ser->flags |= SER_DETECT;
			}
		}
	}
	return 0;
}

static int ser_mount(struct ser_trans *trans, const char *name, char *options)
{
	struct iofs_driver		*drv = trans->trans.driver;
	struct ser_opts			opts;
	struct sigevent			ev;
	struct iofs_globals		*g;
	struct ser_cfg			*cfg;
	int						err;

	memset(&opts, 0, sizeof opts);
	opts.baud_lo = 19200;
	opts.baud_hi = 57600;
	if (trans->cfgs == NULL) {
		g = drv->globals;
		if ((trans->code = pulse_attach(g->dpp, MSG_FLAG_ALLOC_PULSE, 0, ser_pulse, trans)) == -1)
			return errno;
		SIGEV_PULSE_INIT(&ev, g->coid, -1, trans->code, -1);
		procmgr_event_notify(PROCMGR_EVENT_PATHSPACE, &ev);
	}
	if ((err = ser_options(drv, &opts, options)) != EOK)
		return err;
	if ((cfg = calloc(1, sizeof *cfg)) == NULL)
		return ENOMEM;
	cfg->baud_lo = opts.baud_lo;
	cfg->baud_hi = opts.baud_hi;
	cfg->flags = opts.flags;
	cfg->name = strdup(name);
	cfg->devpat = strdup(opts.dev != NULL ? opts.dev : "ser1");
	if (opts.audio != NULL && strcmp(opts.audio, "none") != 0) {
		if (strcmp(opts.audio, "default") == 0) {
			opts.audio = alloca(1024);
			strcpy(opts.audio, "snd:");
			netmgr_ndtostr(ND2S_DIR_SHOW, ND_LOCAL_NODE, opts.audio + 4, 1024 - 6);
			strcat(opts.audio, "dev/snd/pcmC0D0c#Mic In");
		}
		cfg->audio = strdup(opts.audio);
	}
	ser_scan(trans, cfg);
	cfg->next = trans->cfgs;
	trans->cfgs = cfg;
	return EOK;
}

static int ser_unmount(struct ser_trans *trans)
{
	struct ser_ipod			*ser;
	struct ser_cfg			*cfg;

	for (ser = trans->devs; ser != NULL; ser = NULL) {
		trans->devs = NULL;
		if (ser->fd2 != -1)
			close(ser->fd2);
		if (ser->fd != -1)
			close(ser->fd);
		for (cfg = ser->cfg; ser != NULL; ser = ser->next) {
			if (cfg->dev == (struct ipod_dev *)trans)
				cfg->dev = NULL;
		}
		free(ser);
	}
	return 0;
}

static void ser_info(struct ipod_dev *dev, void *data)
{
	struct ipod_info		*info = data;
	struct ser_ipod			*ser;
	char					buf[256];

	if ((ser = dev->priv) != NULL && ser->fd != -1) {
		if (iofdinfo(ser->fd, 0, NULL, buf, sizeof buf) != -1)
			xmlbuf_add(info->xml, "dev", buf);
	}
}

static struct ser_trans ser_trans = {
	{
		"ipod_transport",
		NULL, NULL, { NULL, NULL }, NULL,
		(int (*)(struct ipod_transport *, const char *, char *))ser_mount,
		(int (*)(struct ipod_transport *))ser_unmount,
		NULL,
		ser_open,
		ser_status,
		ser_write,
		ser_read,
		ser_info,
	},
};

static const struct iofs_type ser_types[] = {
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
	{ "=Sipodmount", 0x1098 },
	{ "=Sipodattr", 0x128 },
	{ "=Sipodinode", 0x450 },
	{ "=Sipoddevice", 0x118 },
	{ "=Sipoddriver", 0x78 },
	{ "=Itransport_ver", 1 },
	{ "=Stransport", sizeof(struct ipod_transport) },
	{ NULL, 0 },
};

struct iofs_module iofs_module = {
	"ser_ipod",
	0x100,
	ser_types,
	{ NULL },
	&ser_trans.trans,
};

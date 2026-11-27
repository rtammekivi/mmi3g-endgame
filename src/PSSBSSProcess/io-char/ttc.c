/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <alloca.h>
#include <libgen.h>
#include <sys/procmgr.h>
#include <sys/rsrcdbmgr.h>
#include "iochar.h"
#include <sys/dispatch.h>

int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb);
int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_082321a0");
int io_close_dup(resmgr_context_t *ctp, io_close_t *msg, RESMGR_OCB_T *ocb);
int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08236ec0");
int io_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb);
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08237860");
int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb);
int io_unblock_connect(resmgr_context_t *ctp, io_pulse_t *msg, TTYDEV *dev, void *reserved);
int io_pathconf(resmgr_context_t *ctp, io_pathconf_t *msg, RESMGR_OCB_T *ocb);
int tte(message_context_t *ctp, int code, unsigned flags, void *handle);
int timer_tick(message_context_t *ctp, int code, unsigned flags, void *handle);
int iochar_pm_pulse(message_context_t *ctp, int code, unsigned flags, void *handle);
void timer_queue(TTYDEV *dev);
TTYWAIT *wait_add(TTYWAIT **queue, resmgr_context_t *ctp, int offset);
int iochar_init_power(TTYDEV *dev);

static const cc_t default_cc[NCCS] = {
	0x03, 0x1c, 0x7f, 0x15, 0x04, 0x00, 0x00, 0x00,
	0x11, 0x13, 0x1a, 0x00, 0x00, 0x00, 0x00, 0x16,
	0x01, 0x00, 0x00, 0x00, 0x1b, 0x5b, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x44, 0x43, 0x41, 0x42,
	0x40, 0x50, 0x00, 0x00, 0x48, 0x59, 0x00, 0x00
};

static char *opts[] = {
	"pmm_parent",
	"pm_noflw",
	"highwater",
	"priority",
	"disable",
	"kdebug",
	"nodaemon",
	NULL
};

int ttc(int type, void *ptr, int arg)
{
	TTYCTRL *tc;
	TTYDEV *dev;
	TTYINIT *dip;
	resmgr_context_t *ctp;
	char *options, *value;
	char *name, *buf, *p;
	TTYWAIT *wp;
	int len;

	switch (type) {
	case TTC_INIT_PROC:
		tc = ptr;
		if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
			slogf(6, 3, "io-char: Unable to obtain I/O privity. You must be userid root");
			fprintf(stderr, "Unable to obtain I/O privity. You must be userid root.\n");
			exit(1);
		}
		iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &iochar_connect_funcs, _RESMGR_IO_NFUNCS, &iochar_io_funcs);
		iochar_io_funcs.read = io_read;
		iochar_io_funcs.write = io_write;
		iochar_io_funcs.close_dup = io_close_dup;
		iochar_io_funcs.close_ocb = io_close_ocb;
		iochar_io_funcs.notify = io_notify;
		iochar_io_funcs.devctl = io_devctl;
		iochar_io_funcs.unblock = io_unblock;
		iochar_connect_funcs.unblock = (void *)io_unblock_connect;
		iochar_io_funcs.pathconf = io_pathconf;
		if ((tc->dpp = dispatch_create()) == NULL) {
			slogf(6, 3, "io-char: Unable to create dispatch context");
			fprintf(stderr, "Unable to create dispatch context.\n");
			exit(1);
		}
		if ((tc->event.sigev_code = pulse_attach(tc->dpp, MSG_FLAG_ALLOC_PULSE, 0, tte, NULL)) == -1) {
			slogf(6, 3, "io-char: Unable to attach event pulse");
			fprintf(stderr, "Unable to attach event pulse.\n");
			exit(1);
		}
		if ((tc->timer.sigev_code = pulse_attach(tc->dpp, MSG_FLAG_ALLOC_PULSE, 0, timer_tick, NULL)) == -1) {
			slogf(6, 3, "io-char: Unable to attach timer pulse");
			fprintf(stderr, "Unable to attach timer pulse.\n");
			exit(1);
		}
		if ((tc->pm_pulse = pulse_attach(tc->dpp, MSG_FLAG_ALLOC_PULSE, 0, iochar_pm_pulse, NULL)) == -1) {
			slogf(6, 3, "io-char: Unable to attach power management pulse");
			fprintf(stderr, "Unable to attach power management pulse.\n");
			exit(1);
		}
		if ((tc->coid = message_connect(tc->dpp, MSG_FLAG_SIDE_CHANNEL)) == -1) {
			slogf(6, 3, "io-char: Unable to attach channel and connection");
			fprintf(stderr, "Unable to attach channel and connection.\n");
			exit(1);
		}
		tc->timer.sigev_notify = tc->event.sigev_notify = SIGEV_PULSE;
		tc->timer.sigev_coid = tc->event.sigev_coid = tc->coid;
		tc->timer.sigev_priority = tc->event.sigev_priority = arg;
		tc->timer.sigev_value.sival_int = tc->event.sigev_value.sival_int = 0;
		tc->timerid = -1;
		tc->event_queue = _smalloc(tc->max_devs * sizeof(TTYDEV *));
		break;
	case TTC_INIT_CC:
		dev = ptr;
		dev->io_devctlext = NULL;
		dev->notify[0].cnt = dev->notify[1].cnt = dev->notify[2].cnt = INT_MAX;
		iofunc_attr_init(&dev->attr, S_IFCHR | 0666, NULL, NULL);
		dev->attr.mount = &dev->mount;
		memset(&dev->winsize, 0, sizeof dev->winsize);
		memcpy(dev->c_cc, default_cc, sizeof dev->c_cc);
		break;
	case TTC_INIT_RAW:
	case TTC_INIT_EDIT:
		dip = ptr;
		dip->c_cflag = CREAD | HUPCL | CS8 | 0x3;
		dip->c_iflag = IMAXBEL;
		dip->c_lflag = ECHOKE | ECHOCTL | ECHOE;
		dip->c_oflag = ONLCR;
		ttc(TTC_SET_OPTION, dip, type == TTC_INIT_EDIT ? 'e' : 'E');
		break;
	case TTC_SET_OPTION:
		dip = ptr;
		switch (arg) {
		case 'b':
			dip->baud = strtoul(optarg, NULL, 0);
			break;
		case 'e':
			dip->c_cflag &= ~(IHFLOW | OHFLOW);
			dip->c_lflag |= IEXTEN | ECHO | ICANON | ISIG;
			dip->c_iflag |= IXOFF | IXON | ICRNL | BRKINT;
			dip->c_oflag |= OPOST;
			break;
		case 'E':
			dip->c_lflag &= ~(IEXTEN | ECHO | ICANON | ISIG);
			dip->c_iflag &= ~(IXOFF | IXON | ICRNL | BRKINT);
			dip->c_oflag &= ~OPOST;
			break;
		case 'f':
			dip->c_cflag |= IHFLOW | OHFLOW;
			break;
		case 'F':
			dip->c_cflag &= ~(IHFLOW | OHFLOW);
			break;
		case 's':
			dip->c_iflag |= IXON | IXOFF;
			break;
		case 'S':
			dip->c_iflag &= ~(IXON | IXOFF);
			break;
		case 'C':
			dip->csize = strtoul(optarg, NULL, 0);
			break;
		case 'I':
			dip->isize = strtoul(optarg, NULL, 0);
			break;
		case 'O':
			if ((dip->osize = strtoul(optarg, NULL, 0)) <= OBUF_SAFETY) {
				slogf(6, 3, "io-char: obuf size must be greater then %d, setting obuf to min size of %d", OBUF_SAFETY, OBUF_SAFETY + 1);
				dip->osize = OBUF_SAFETY + 1;
			}
			break;
		case 'o':
			p = options = optarg;
			goto test;
			do {
				switch (getsubopt(&options, opts, &value)) {
				case 0:
					dip->pmm_parent = value;
					break;
				case 1:
					dip->pmflags |= PWR_INIT_DRVNOFLOWCTL;
					break;
				case 2:
					if (value == NULL)
						dip->highwater = 0;
					else
						dip->highwater = strtoul(value, NULL, 0);
					break;
				case 3:
					if (value)
						ttyctrl.event.sigev_priority = ttyctrl.timer.sigev_priority = strtoul(value, NULL, 0);
					break;
				case 4:
					if (value) {
						if (strcmp(value, "rx") == 0)
							dip->c_cflag &= ~CREAD;
						else
							fprintf(stderr, "Invalid disable value \"%s\"\n", value);
					}
					break;
				case 5:
					ttyctrl.flags |= 1;
					break;
				case 6:
					ttyctrl.flags |= 2;
					break;
				}
next:
				p = options;
test:
				;
			} while (*p);
			break;
		case 'v':
			dip->verbose++;
			break;
		default:
			return arg;
		}
		break;
	case TTC_INIT_START:
		tc = ptr;
		if ((ctp = dispatch_context_alloc(tc->dpp)) == NULL) {
			slogf(6, 3, "io-char: Unable to allocate resmgr context");
			fprintf(stderr, "Could not allocate resmgr context.\n");
			exit(1);
		}
		if (!(ttyctrl.flags & 2))
			procmgr_daemon(0, PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL);
		tc->timerid = TimerCreate(CLOCK_REALTIME, &tc->timer);
		for (;;) {
			if ((ctp = dispatch_block(ctp)) == NULL)
				exit(0);
			dispatch_handler(ctp);
		}
	case TTC_INIT_TTYNAME:
		dev = ptr;
		name = dev->name;
		if ((len = strlen(name) + 10) > TTY_NAME_MAX)
			return -1;
		if ((buf = alloca(len)) == NULL)
			return -1;
		if (arg & USE_GENERIC_CLASS)
			memcpy(buf, "dev", 4);
		else {
			memcpy(buf, "char-", 6);
			strcat(buf, basename(name));
		}
		if (((dev->attr.rdev = rsrcdbmgr_devno_attach(buf, (arg & NUMBER_DEV_FROM_USER) ? GET_NAME_NUMBER(arg) : -1, 0)) & 0x3ff) == 0)
			dev->attr.rdev = -1;
		while (dev->attr.rdev == -1) {
			if (((dev->attr.rdev = rsrcdbmgr_devno_attach(buf, -1, 0)) & 0x3ff) == 0)
				dev->attr.rdev = -1;
		}
		if (arg & USE_GENERIC_CLASS)
			sprintf(buf, "%s", name);
		else
			sprintf(buf, "%s%d", name, dev->attr.rdev & 0x3ff);
		strncpy(dev->name, buf, TTY_NAME_MAX);
		break;
	case TTC_TTY_DETACH:
		dev = ptr;
		if (arg == 0) {
			resmgr_detach(ttyctrl.dpp, dev->id, _RESMGR_DETACH_PATHNAME);
			for (wp = dev->waiting_read; wp; wp = wp->next)
				MsgError(wp->rcvid, EBADF);
			for (wp = dev->waiting_write; wp; wp = wp->next)
				MsgError(wp->rcvid, EBADF);
			for (wp = dev->waiting_drain; wp; wp = wp->next)
				MsgError(wp->rcvid, EBADF);
			for (wp = dev->waiting_open; wp; wp = wp->next)
				MsgError(wp->rcvid, EBADF);
			for (wp = dev->waiting_devctl; wp; wp = wp->next)
				MsgError(wp->rcvid, EBADF);
			resmgr_detach(ttyctrl.dpp, dev->id, 0);
		}
		rsrcdbmgr_devno_detach(dev->attr.rdev, 0);
		break;
	case TTC_INIT_POWER:
		iochar_init_power(ptr);
		break;
	case TTC_INIT_ATTACH: {
		resmgr_attr_t rattr = { 8, 10 };

		dev = ptr;
		dev->id = resmgr_attach(ttyctrl.dpp, &rattr, dev->name, _FTYPE_ANY, arg & _RESMGR_FLAG_SELF, &iochar_connect_funcs, &iochar_io_funcs, dev);
		resmgr_devino(dev->id, &dev->mount.dev, &dev->attr.inode);
		ttyctrl.num_devs++;
		if ((dev->c_iflag & IXOFF) && (dev->power.pmd.cur_attr->drvprivate.flags & PM_MODE_HW_RXTX) == PM_MODE_HW_RXTX) {
			tx_inject(dev, dev->c_cc[VSTART]);
			kick(dev);
		}
		break;
	}
	case TTC_TIMER_QUEUE:
		timer_queue(ptr);
		break;
	case TTC_INIT_PTY:
		((TTYINITPTY *)ptr)->wait_add = wait_add;
		break;
	default:
		slogf(6, 3, "io-char: Unknown ttc option type = 0x%08x", type);
		printf("Unknown ttc option type = 0x%08x\n", type);
		return -1;
	}
	return 0;
}

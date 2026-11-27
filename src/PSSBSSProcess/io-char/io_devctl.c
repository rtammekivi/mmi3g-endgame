/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <signal.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <sys/dcmd_chr.h>
#include <sys/procmgr.h>
#include "iochar.h"

int iochar_endian_swap(resmgr_context_t *ctp, int dcmd, void *data);
int devctl_wait_power(resmgr_context_t *ctp, TTYDEV *dev, int nonblock, uint32_t drvflag);
int wait_drain(resmgr_context_t *ctp, TTYDEV *dev);
void set_fwd(TTYDEV *dev, unsigned char c);
int tcflush_dev(TTYDEV *dev, int queue);
int tto_checkclients(TTYDEV *dev) __asm__("FUN_08235ea0");
int job(resmgr_context_t *ctp, TTYDEV *dev, struct _client_info *info, int signo);
void timer_queue(TTYDEV *dev);
int FUN_082358a0(resmgr_context_t *ctp, TTYWAIT **queue, struct _client_info *cinfo, int nonblock, TTYWAIT **wpp);
void FUN_08235b00(void *unused, TTYWAIT **queue);
TTYWAIT *wait_add(TTYWAIT **queue, resmgr_context_t *ctp, int offset);
int iochar_pm_activate(TTYDEV *dev, unsigned flags);
int tti_edit(TTYDEV *dev, unsigned c) __asm__("FUN_0823a300");
extern int pmd_lock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b280");
extern int pmd_unlock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b320");

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;
	void *data = _DEVCTL_DATA(msg->i);
	int nbytes = 0;
	int nonblock = ocb->ioflag & O_NONBLOCK;
	int status;
	struct _client_info info;
	TTYWAIT *wp;
	volatile unsigned *flagsp;
	unsigned char *p;
	int n, tmr;
	TTYDEV *pdev;
	pmd_attr_t *pmd;

	if ((status = iofunc_devctl_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
		return status;
	if ((status = iochar_endian_swap(ctp, msg->i.dcmd, data)) != EOK)
		return status;
	status = 0;
	switch (msg->i.dcmd) {
	case DCMD_CHR_TCGETATTR:
		if (dev->flags & NOTTY)
			dev = dev->extra;
		((struct termios *)data)->c_cflag = dev->c_cflag;
		((struct termios *)data)->c_iflag = dev->c_iflag;
		((struct termios *)data)->c_lflag = dev->c_lflag;
		((struct termios *)data)->c_oflag = dev->c_oflag;
		((struct termios *)data)->c_ispeed = ((struct termios *)data)->c_ospeed = dev->baud;
		{
			struct termios *t = data;

			memcpy(t->c_cc, dev->c_cc, NCCS);
		}
		nbytes = sizeof(struct termios);
		break;
	case DCMD_CHR_TCSETATTRF:
		if (dev->c_cflag & IHFLOW) {
			if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_CTRL)))
				return status;
		}
		if (dev->c_iflag & IXOFF) {
			if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_TX)))
				return status;
		}
		if ((status = tcflush_dev(dev, TCIFLUSH)))
			return status;
	case DCMD_CHR_TCSETATTRD:
		if ((status = wait_drain(ctp, dev)))
			return status;
	case DCMD_CHR_TCSETATTR:
		if (dev->flags & NOTTY)
			dev = dev->extra;
		if ((status = job(ctp, dev, NULL, SIGTTOU)))
			return status;
		if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_ALL)))
			return status;
		if ((((struct termios *)data)->c_iflag & IXOFF) && !(dev->c_iflag & IXOFF))
			((struct termios *)data)->c_cflag &= ~IHFLOW;
		else if ((((struct termios *)data)->c_cflag & IHFLOW) && !(dev->c_cflag & IHFLOW))
			((struct termios *)data)->c_iflag &= ~IXOFF;
		if ((((struct termios *)data)->c_iflag & IXON) && !(dev->c_iflag & IXON))
			((struct termios *)data)->c_cflag &= ~OHFLOW;
		else if ((((struct termios *)data)->c_cflag & OHFLOW) && !(dev->c_cflag & OHFLOW))
			((struct termios *)data)->c_iflag &= ~IXON;
		if ((dev->c_lflag & ICANON) && !(((struct termios *)data)->c_lflag & ICANON)) {
			dev_lock(dev);
			dev->cbuf.cnt = 0;
			dev->cbuf.tail = dev->cbuf.head = dev->cbuf.buff;
			dev_unlock(dev);
		}
		if (dev->flags & IHW_PAGED) {
			if ((dev->c_iflag & IXOFF) && !(((struct termios *)data)->c_iflag & IXOFF)) {
				atomic_clr(&dev->flags, ISW_PAGED);
				tx_inject(dev, dev->c_cc[VSTART]);
				kick(dev);
			}
			if ((dev->c_cflag & IHFLOW) && !(((struct termios *)data)->c_cflag & IHFLOW)) {
				atomic_clr(&dev->flags, IHW_PAGED);
				tto(dev, TTO_CTRL, 0x22);
			}
		}
		if (dev->flags & OSW_PAGED) {
			if (((dev->c_cflag & OHFLOW) && !(((struct termios *)data)->c_cflag & OHFLOW)) || (dev->c_iflag & IXON)) {
				atomic_clr(&dev->flags, OSW_PAGED);
				kick(dev);
			}
		}
		dev->c_cflag = ((struct termios *)data)->c_cflag;
		dev->c_iflag = ((struct termios *)data)->c_iflag;
		dev->c_lflag = ((struct termios *)data)->c_lflag;
		dev->c_oflag = ((struct termios *)data)->c_oflag;
		if (dev->baud != ((struct termios *)data)->c_ospeed) {
			if (((struct termios *)data)->c_ospeed == 0) {
				dev->un.s.dtr_tmr = 7;
				tto(dev, TTO_CTRL, 0x10);
				timer_queue(dev);
			}
			dev->baud = ((struct termios *)data)->c_ospeed;
		}
		{
			struct termios *t = data;

			memcpy(dev->c_cc, t->c_cc, NCCS);
		}
		set_fwd(dev, (((struct termios *)data)->c_lflag & ICANON) ? 0 : ((struct termios *)data)->c_cc[VFWD]);
		tto(dev, TTO_STTY, 0);
		break;
	case DCMD_CHR_TCFLOW:
		if ((status = job(ctp, dev, NULL, SIGTTOU)))
			return status;
		switch (*(int *)data) {
		case TCOOFF:
			if (dev->c_iflag & IXON) {
				atomic_set(&dev->flags, OSW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 32);
			}
			break;
		case TCOON:
			if (dev->c_iflag & IXON) {
				atomic_clr(&dev->flags, OSW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 32);
				kick(dev);
			}
			break;
		case TCIOFF:
			if (dev->c_iflag & IXOFF) {
				if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_TX)))
					return status;
				atomic_set(&dev->flags, ISW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 16);
				tx_inject(dev, dev->c_cc[VSTOP]);
				kick(dev);
			}
			break;
		case TCION:
			if (dev->c_iflag & IXOFF) {
				if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_TX)))
					return status;
				atomic_clr(&dev->flags, ISW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 16);
				tx_inject(dev, dev->c_cc[VSTART]);
				kick(dev);
			}
			break;
		case TCOOFFHW:
			if (dev->c_cflag & OHFLOW) {
				atomic_set(&dev->flags, OHW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 32);
			}
			break;
		case TCOONHW:
			if (dev->c_cflag & OHFLOW) {
				atomic_clr(&dev->flags, OHW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 32);
				kick(dev);
			}
			break;
		case TCIOFFHW:
			if (dev->c_cflag & IHFLOW) {
				if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_CTRL)))
					return status;
				atomic_set(&dev->flags, IHW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 16);
				tto(dev, TTO_CTRL, 0x20);
			}
			break;
		case TCIONHW:
			if (dev->c_cflag & IHFLOW) {
				if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_CTRL)))
					return status;
				atomic_clr(&dev->flags, IHW_PAGED);
				if (dev->verbose > 2)
					atomic_set(&dev->eflags, 16);
				tto(dev, TTO_CTRL, 0x22);
			}
			break;
		default:
			return EINVAL;
		}
		if (dev->verbose > 2)
			iochar_send_event(dev);
		return EOK;
	case DCMD_CHR_TCFLUSH:
		if ((status = job(ctp, dev, NULL, SIGTTOU)))
			return status;
		if (dev->c_cflag & IHFLOW) {
			if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_CTRL)))
				return status;
		}
		if (dev->c_iflag & IXOFF) {
			if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_TX)))
				return status;
		}
		if ((status = tcflush_dev(dev, *(int *)data)) == EOK)
			break;
		if (tto_checkclients(dev))
			iochar_send_event(dev);
		return status;
	case DCMD_CHR_TCDRAIN:
		if ((status = job(ctp, dev, NULL, SIGTTOU)))
			return status;
		return wait_drain(ctp, dev);
	case DCMD_CHR_TCGETPGRP:
		if ((status = ConnectClientInfo_r(ctp->info.scoid, &info, 0)))
			return status;
		if (info.sid != dev->huppid)
			return ENOTTY;
		status = *(int *)data = dev->brkpgrp;
		nbytes = sizeof(pid_t);
		break;
	case DCMD_CHR_TCSETPGRP:
		if ((status = ConnectClientInfo_r(ctp->info.scoid, &info, 0)))
			return status;
		if (info.sid != dev->huppid)
			return ENOTTY;
		if (procmgr_session(ctp->info.nd, info.sid, *(int *)data, PROCMGR_SESSION_SETPGRP) == -1)
			return errno;
		dev->brkpgrp = *(int *)data;
		break;
	case DCMD_CHR_TCGETSID:
		status = *(int *)data = dev->huppid;
		nbytes = sizeof(pid_t);
		break;
	case DCMD_CHR_TCSETSID:
		if (ctp->info.pid != 1)
			return ENOSYS;
		if (dev->huppid && *(int *)data)
			return EPERM;
		ocb->flags |= 1;
		dev->brkpgrp = dev->huppid = *(int *)data;
		break;
	case DCMD_CHR_TTYINFO:
		strncpy(((struct _ttyinfo *)data)->ttyname, dev->name, TTY_NAME_MAX);
		((struct _ttyinfo *)data)->opencount = dev->attr.count;
		nbytes = sizeof(struct _ttyinfo);
		break;
	case DCMD_CHR_ISATTY:
		if (dev->flags & NOTTY)
			return ENOTTY;
		nbytes = 0;
		break;
	case DCMD_CHR_SERCTL:
		wp = NULL;
		pmd = &dev->power.pmd;
		if ((status = job(ctp, dev, NULL, SIGTTOU)))
			return status;
		if ((status = FUN_082358a0(ctp, &dev->waiting_devctl, NULL, nonblock, &wp)))
			return status;
		pmd_lock_shared_x(pmd);
		if ((n = iochar_pm_activate(dev, PM_MODE_HW_CTRL))) {
			if (n == EAGAIN && nonblock) {
				pmd_unlock_shared_x(pmd);
				return EAGAIN;
			}
			if (!wp)
				wait_add(&dev->waiting_devctl, ctp, 0);
			pmd_unlock_shared_x(pmd);
			return _RESMGR_NOREPLY;
		}
		pmd_unlock_shared_x(pmd);
		tmr = (((unsigned)*(int *)data >> 16) + 49) / 50;
		if (wp && (dev->xflags & 8)) {
			if (*(int *)data & 0x10)
				*(int *)data &= 0xffee;
			else if (*(int *)data & 0x40)
				*(int *)data &= 0xffbb;
			else if (*(int *)data & 0x80)
				*(int *)data &= 0xff77;
			FUN_08235b00(dev, &dev->waiting_devctl);
			atomic_clr(&dev->xflags, 8);
			if (dev->waiting_write) {
				atomic_set(&dev->flags, EVENT_WRITE);
				iochar_send_event(dev);
			}
			break;
		}
		if (*(int *)data & 0xd0) {
			atomic_set(&dev->xflags, 8);
			if ((status = wait_drain(ctp, dev)))
				return status;
			if (*(int *)data & 0x10) {
				dev->un.s.dtr_tmr = tmr;
				tto(dev, TTO_CTRL, *(int *)data & 0x11);
			} else if (*(int *)data & 0x40) {
				dev->un.s.brk_tmr = tmr;
				tto(dev, TTO_CTRL, *(int *)data & 0x44);
			} else if (*(int *)data & 0x80) {
				dev->un.s.spare_tmr = tmr;
				tto(dev, TTO_CTRL, *(int *)data & 0x88);
			}
			if (tmr && !nonblock) {
				wait_add(&dev->waiting_devctl, ctp, 0);
				timer_queue(dev);
				return _RESMGR_NOREPLY;
			}
			atomic_clr(&dev->xflags, 8);
			break;
		}
		if (*(int *)data & 0xf0f0)
			tto(dev, TTO_CTRL, *(int *)data);
		break;
	case DCMD_CHR_LINESTATUS:
		if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_REGREAD)))
			return status;
		*(int *)data = tto(dev, TTO_LINESTATUS, 0);
		nbytes = sizeof(int);
		break;
	case DCMD_CHR_TCINJECTC:
		if ((status = job(ctp, dev, NULL, SIGTTOU)))
			return status;
		if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_ALL)))
			return status;
		if ((n = msg->i.nbytes) > 256U)
			n = 256;
		for (p = data; n; n--)
			tti_edit(dev, *p++);
		flagsp = &dev->flags;
		atomic_set(flagsp, EVENT_READ);
		dev_lock(dev);
		if ((dev->flags & EVENT_QUEUED) == 0) {
			ttyctrl.event_queue[ttyctrl.num_events++] = dev;
			atomic_set(flagsp, EVENT_QUEUED);
			dev_unlock(dev);
			MsgSendPulse(ttyctrl.event.sigev_coid, ttyctrl.event.sigev_priority, ttyctrl.event.sigev_code, 0);
		} else
			dev_unlock(dev);
		break;
	case DCMD_CHR_TCINJECTR:
		if ((status = job(ctp, dev, NULL, SIGTTOU)))
			return status;
		if ((status = devctl_wait_power(ctp, dev, nonblock, PM_MODE_HW_ALL)))
			return status;
		if ((n = dev->ibuf.size - dev->ibuf.cnt) > msg->i.nbytes)
			n = msg->i.nbytes;
		for (p = data; n; n--)
			status |= tti(dev, *p++);
		if (status) {
			dev_lock(dev);
			if ((dev->flags & EVENT_QUEUED) == 0) {
				ttyctrl.event_queue[ttyctrl.num_events++] = dev;
				atomic_set(&dev->flags, EVENT_QUEUED);
				dev_unlock(dev);
				MsgSendPulse(ttyctrl.event.sigev_coid, ttyctrl.event.sigev_priority, ttyctrl.event.sigev_code, 0);
			} else
				dev_unlock(dev);
		}
		status = 0;
		break;
	case DCMD_CHR_GETOBAND:
		if (!(dev->flags & OBAND_DATA))
			return EAGAIN;
		atomic_clr(&dev->flags, OBAND_DATA);
		*(unsigned char *)data = dev->oband_data;
		nbytes = 1;
		dev->oband_data = 0;
		break;
	case DCMD_CHR_PUTOBAND:
		if (!(dev->flags & ISAPTY))
			return EINVAL;
		pdev = dev->extra;
		pdev->oband_data = *(unsigned char *)data;
		atomic_set(&pdev->flags, OBAND_DATA);
		iofunc_notify_trigger(pdev->notify, 1, IOFUNC_NOTIFY_OBAND);
		break;
	case DCMD_CHR_GETSIZE:
		memcpy(data, &dev->winsize, sizeof(struct winsize));
		nbytes = sizeof(struct winsize);
		break;
	case DCMD_CHR_SETSIZE:
		if (memcmp(&dev->winsize, data, sizeof(struct winsize))) {
			memcpy(&dev->winsize, data, sizeof(struct winsize));
			if (!(dev->flags & NOTTY))
				job(ctp, dev, NULL, SIGWINCH);
			if (dev->flags & ISAPTY) {
				pdev = dev->extra;
				pdev->winsize = dev->winsize;
				job(ctp, pdev, NULL, SIGWINCH);
			}
		}
		break;
	case DCMD_CHR_ISCHARS:
		status = *(int *)data = dev->ibuf.cnt;
		nbytes = sizeof(int);
		break;
	case DCMD_CHR_OSCHARS:
		status = *(int *)data = dev->obuf.cnt;
		nbytes = sizeof(int);
		break;
	case DCMD_CHR_ISSIZE:
		status = *(int *)data = dev->ibuf.size;
		nbytes = sizeof(int);
		break;
	case DCMD_CHR_OSSIZE:
		status = *(int *)data = dev->obuf.size;
		nbytes = sizeof(int);
		break;
	default:
		if (dev->io_devctlext)
			return dev->io_devctlext(ctp, msg, ocb);
		return ENOSYS;
	}
	iochar_endian_swap(ctp, ~msg->i.dcmd, data);
	msg->o.ret_val = status;
	return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes);
}

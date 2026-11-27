/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <signal.h>
#include "iochar.h"

int job(resmgr_context_t *ctp, TTYDEV *dev, struct _client_info *info, int signo);
void notify_waiting(resmgr_context_t *ctp, TTYDEV *dev, TTYWAIT **queue);
void check_drain(resmgr_context_t *ctp, TTYDEV *dev);
int tcflush_dev(TTYDEV *dev, int queue);
int tto_checkclients(TTYDEV *dev) __asm__("FUN_08235ea0");
extern int pmd_lock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b280");
extern int pmd_unlock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b320");
extern int pmd_power_activate(pmd_attr_t *pmd, unsigned flags) __asm__("FUN_0823acc0");

int tte(resmgr_context_t *ctp, int code, unsigned flags, void *handle)
{
	TTYDEV *dev;
	struct _client_info info;
	iofunc_notify_event_t *ne;
	int found;
	TTYCTRL *tc = &ttyctrl;

	ctp->info.nd = 0;
	InterruptLock(&tc->lock);
	while (tc->num_events) {
		dev = tc->event_queue[--tc->num_events];
		atomic_clr(&dev->flags, EVENT_QUEUED);
		InterruptUnlock(&ttyctrl.lock);
		if (dev->flags & EVENT_NOTIFY_INPUT) {
			found = 0;
			atomic_clr(&dev->flags, EVENT_NOTIFY_INPUT);
			for (ne = dev->notify[0].list; ne; ne = ne->next) {
				if (ne->cnt != INT_MAX) {
					ConnectClientInfo_r(ne->scoid, &info, 0);
					found = 1;
					if (info.sid == dev->huppid && (info.flags & _NTO_CI_BKGND_PGRP))
						ne->cnt = INT_MAX - 1;
					else if (ne->cnt == INT_MAX - 1)
						ne->cnt = 1;
				}
			}
			if (found && dev->notify[0].cnt <= dev->ibuf.cnt && (dev->notify[0].cnt || (dev->xflags & 4))) {
				do
					iofunc_notify_trigger(dev->notify, dev->ibuf.cnt, IOFUNC_NOTIFY_INPUT);
				while (dev->notify[0].cnt <= dev->ibuf.cnt);
			}
			atomic_clr(&dev->xflags, 4);
		}
		if (dev->flags & EVENT_NOTIFY_OUTPUT) {
			atomic_clr(&dev->flags, EVENT_NOTIFY_OUTPUT);
			do
				iofunc_notify_trigger(dev->notify, dev->obuf.size - dev->obuf.cnt - OBUF_SAFETY, IOFUNC_NOTIFY_OUTPUT);
			while (dev->notify[1].cnt <= dev->obuf.size - dev->obuf.cnt - OBUF_SAFETY);
		}
		if (dev->flags & EVENT_NOTIFY_OBAND) {
			atomic_clr(&dev->flags, EVENT_NOTIFY_OBAND);
			do
				iofunc_notify_trigger(dev->notify, 1, IOFUNC_NOTIFY_OBAND);
			while (dev->notify[2].cnt <= 1);
		}
		if (dev->flags & EVENT_TTO) {
			atomic_clr(&dev->flags, EVENT_TTO);
			tto(dev, TTO_EVENT, 0);
		}
		if (dev->flags & EVENT_SIGHUP) {
			if (dev->verbose > 2)
				slogf(6, 3, "io-char: Carrier lost (hangup) on %s", dev->name);
			atomic_clr(&dev->flags, EVENT_SIGHUP);
			job(ctp, dev, NULL, SIGHUP);
			if (dev->xflags & 2) {
				if (dev->waiting_read) {
					dev->timeout = 0;
					atomic_set(&dev->flags, EVENT_TIMEOUT);
				}
				notify_waiting(ctp, dev, &dev->waiting_read);
				notify_waiting(ctp, dev, &dev->waiting_write);
			}
		}
		if (dev->flags & EVENT_READ) {
			atomic_clr(&dev->flags, EVENT_READ);
			notify_waiting(ctp, dev, &dev->waiting_read);
		}
		if (dev->flags & EVENT_WRITE) {
			atomic_clr(&dev->flags, EVENT_WRITE);
			notify_waiting(ctp, dev, &dev->waiting_write);
		}
		if (dev->power.flags & PWR_EVENT_DEVWAKEUP) {
			atomic_clr(&dev->power.flags, PWR_EVENT_DEVWAKEUP);
			if (dev->verbose > 4)
				slogf(6, 3, "io-char: tte - device wakeup request on %s", dev->name);
			pmd_lock_shared_x(&dev->power.pmd);
			pmd_power_activate(&dev->power.pmd, PM_MODE_HWEVENT);
			pmd_unlock_shared_x(&dev->power.pmd);
		}
		if (dev->power.flags & PWR_EVENT_DEVCTL) {
			atomic_clr(&dev->power.flags, PWR_EVENT_DEVCTL);
			if (dev->waiting_devctl == NULL)
				atomic_clr(&dev->xflags, 8);
			else
				notify_waiting(ctp, dev, &dev->waiting_devctl);
		}
		if (dev->flags & EVENT_DRAIN)
			check_drain(ctp, dev);
		if (dev->flags & EVENT_SIGBRK) {
			if (dev->verbose > 2) {
				if (dev->lflags & 16) {
					atomic_clr(&dev->lflags, 16);
					slogf(6, 3, "io-char: Break received on %s", dev->name);
				} else if (dev->lflags & 32) {
					atomic_clr(&dev->lflags, 32);
					slogf(6, 3, "io-char: Interrupt character received on %s", dev->name);
				}
			}
			atomic_clr(&dev->flags, EVENT_SIGBRK);
			job(ctp, dev, NULL, SIGINT);
			if (!(dev->c_lflag & NOFLSH)) {
				tcflush_dev(dev, TCIOFLUSH);
				tto_checkclients(dev);
			}
		}
		if (dev->flags & EVENT_SIGQUIT) {
			if (dev->verbose > 2)
				slogf(6, 3, "io-char: Quit character received on %s", dev->name);
			atomic_clr(&dev->flags, EVENT_SIGQUIT);
			job(ctp, dev, NULL, SIGQUIT);
			if (!(dev->c_lflag & NOFLSH)) {
				tcflush_dev(dev, TCIOFLUSH);
				tto_checkclients(dev);
			}
		}
		if (dev->flags & EVENT_SIGSUSP) {
			if (dev->verbose > 2)
				slogf(6, 3, "io-char: Suspend job-control character received on %s", dev->name);
			atomic_clr(&dev->flags, EVENT_SIGSUSP);
			job(ctp, dev, NULL, SIGTSTP);
			if (!(dev->c_lflag & NOFLSH))
				tcflush_dev(dev, TCIFLUSH);
		}
		if (dev->flags & EVENT_CARRIER) {
			if (dev->verbose > 2)
				slogf(6, 3, "io-char: Carrier detected on %s", dev->name);
			atomic_clr(&dev->flags, EVENT_CARRIER);
			atomic_clr(&dev->xflags, 2);
			notify_waiting(ctp, dev, &dev->waiting_open);
		}
		if (dev->eflags & 64) {
			atomic_clr(&dev->eflags, 64);
			notify_waiting(ctp, dev, &dev->waiting_open);
		}
		if (dev->eflags & 15) {
			if (dev->eflags & 1) {
				slogf(6, 3, "io-char: Parity error on %s", dev->name);
				atomic_clr(&dev->eflags, 1);
			}
			if (dev->eflags & 2) {
				slogf(6, 3, "io-char: Framing error on %s", dev->name);
				atomic_clr(&dev->eflags, 2);
			}
			if (dev->eflags & 4) {
				slogf(6, 3, "io-char: H/W fifo Overrun error on %s", dev->name);
				atomic_clr(&dev->eflags, 4);
			}
			if (dev->eflags & 8) {
				slogf(6, 3, "io-char: S/W buffer Overrun error on %s", dev->name);
				atomic_clr(&dev->eflags, 8);
			}
		}
		if (dev->eflags & 16) {
			atomic_clr(&dev->eflags, 16);
			if (dev->flags & IHW_PAGED) {
				if (dev->lflags & 1) {
					if (dev->c_cflag & IHFLOW) {
						slogf(6, 3, "io-char: Input h/w flow control cleared on %s", dev->name);
						slogf(6, 3, "io-char: Input h/w flow control set on %s", dev->name);
					} else if (dev->c_iflag & IXOFF) {
						slogf(6, 3, "io-char: Input s/w flow control cleared on %s", dev->name);
						slogf(6, 3, "io-char: Input s/w flow control set on %s", dev->name);
					}
				} else if (!(dev->lflags & 1)) {
					if (dev->c_cflag & IHFLOW)
						slogf(6, 3, "io-char: Input h/w flow control set on %s", dev->name);
					else if (dev->c_iflag & IXOFF)
						slogf(6, 3, "io-char: Input s/w flow control set on %s", dev->name);
				}
				atomic_set(&dev->lflags, 1);
			} else {
				if (dev->lflags & 1) {
					if (dev->c_cflag & IHFLOW)
						slogf(6, 3, "io-char: Input h/w flow control cleared on %s", dev->name);
					else if (dev->c_iflag & IXOFF)
						slogf(6, 3, "io-char: Input s/w flow control cleared on %s", dev->name);
				} else if (!(dev->lflags & 1)) {
					if (dev->c_cflag & IHFLOW) {
						slogf(6, 3, "io-char: Input h/w flow control set on %s", dev->name);
						slogf(6, 3, "io-char: Input h/w flow control cleared on %s", dev->name);
					} else if (dev->c_iflag & IXOFF) {
						slogf(6, 3, "io-char: Input s/w flow control set on %s", dev->name);
						slogf(6, 3, "io-char: Input s/w flow control cleared on %s", dev->name);
					}
				}
				atomic_clr(&dev->lflags, 1);
			}
		}
		if (dev->eflags & 32) {
			atomic_clr(&dev->eflags, 32);
			if (dev->flags & OHW_PAGED) {
				if (dev->lflags & 2) {
					if (dev->c_cflag & OHFLOW) {
						slogf(6, 3, "io-char: Output h/w flow control cleared on %s", dev->name);
						slogf(6, 3, "io-char: Output h/w flow control set on %s", dev->name);
					} else if (dev->c_iflag & IXON) {
						slogf(6, 3, "io-char: Output s/w flow control cleared on %s", dev->name);
						slogf(6, 3, "io-char: Output s/w flow control set on %s", dev->name);
					}
				} else if (!(dev->lflags & 2)) {
					if (dev->c_cflag & OHFLOW)
						slogf(6, 3, "io-char: Output h/w flow control set on %s", dev->name);
					else if (dev->c_iflag & IXON)
						slogf(6, 3, "io-char: Output s/w flow control set on %s", dev->name);
				}
				atomic_set(&dev->lflags, 2);
			} else {
				if (dev->lflags & 2) {
					if (dev->c_cflag & OHFLOW)
						slogf(6, 3, "io-char: Output h/w flow control cleared on %s", dev->name);
					else if (dev->c_iflag & IXON)
						slogf(6, 3, "io-char: Output s/w flow control cleared on %s", dev->name);
				} else if (!(dev->lflags & 2)) {
					if (dev->c_cflag & OHFLOW) {
						slogf(6, 3, "io-char: Output h/w flow control set on %s", dev->name);
						slogf(6, 3, "io-char: Output h/w flow control cleared on %s", dev->name);
					} else if (dev->c_iflag & IXON) {
						slogf(6, 3, "io-char: Output s/w flow control set on %s", dev->name);
						slogf(6, 3, "io-char: Output s/w flow control cleared on %s", dev->name);
					}
				}
				atomic_clr(&dev->lflags, 2);
			}
		}
		InterruptLock(&ttyctrl.lock);
	}
	InterruptUnlock(&ttyctrl.lock);
	return 0;
}

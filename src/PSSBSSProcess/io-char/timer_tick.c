/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void notify_waiting(resmgr_context_t *ctp, TTYDEV *dev, TTYWAIT **queue);
void check_drain(resmgr_context_t *ctp, TTYDEV *dev);

int timer_tick(resmgr_context_t *ctp, int code, unsigned flags, void *handle)
{
	TTYCTRL *tc = &ttyctrl;
	TTYDEV *dev, *prev, *d;
	struct _itimer itime;

	for (prev = NULL; (dev = prev ? prev->timer : tc->timer_list) != NULL; prev = dev) {
		d = dev;
		if (dev->timeout && --dev->timeout == 0) {
			atomic_set(&dev->flags, EVENT_TIMEOUT);
			notify_waiting(ctp, dev, &dev->waiting_read);
		}
		if (d->un.tmrs) {
			if (d->un.s.brk_tmr && --d->un.s.brk_tmr == 0) {
				tto(d, 2, 0x40);
				if (d->waiting_devctl == NULL)
					atomic_clr(&d->xflags, 8);
				else
					notify_waiting(ctp, d, &d->waiting_devctl);
			}
			if (d->un.s.dtr_tmr && --d->un.s.dtr_tmr == 0) {
				tto(d, 2, 0x11);
				if (d->waiting_devctl == NULL)
					atomic_clr(&d->xflags, 8);
				else
					notify_waiting(ctp, d, &d->waiting_devctl);
			}
			if (d->un.s.drn_tmr && --d->un.s.drn_tmr == 0) {
				if (d->verbose > 3)
					slogf(6, 3, "io-char: timer_tick - Calling check_drain for %s", d->name);
				check_drain(ctp, d);
			}
			if (d->un.s.spare_tmr && --d->un.s.spare_tmr == 0) {
				tto(d, 2, 0x80);
				if (d->waiting_devctl == NULL)
					atomic_clr(&d->xflags, 8);
				else
					notify_waiting(ctp, d, &d->waiting_devctl);
			}
			if (d->un.s.tx_tmr && --d->un.s.tx_tmr == 0 && tto(d, TTO_DATA, 0))
				iochar_send_event(d);
		}
		if (d->obuf.cnt == 0) {
			if (d->timeout == 0 && d->un.tmrs == 0 && !(d->flags & TIMER_KEEP)) {
				atomic_clr(&d->flags, TIMER_ACTIVE);
				if (prev)
					prev->timer = dev->timer;
				else
					tc->timer_list = dev->timer;
				dev = prev;
			}
		}
	}
	if (tc->timer_list == NULL) {
		itime.interval_nsec = itime.nsec = 0;
		TimerSettime(tc->timerid, 0, &itime, NULL);
	}
	return 0;
}

void timer_remove(TTYDEV *dev)
{
	TTYCTRL *tc = &ttyctrl;
	TTYDEV *p, *prev;

	for (prev = NULL; (p = prev ? prev->timer : tc->timer_list) != NULL; prev = p) {
		if (dev == p) {
			atomic_clr(&p->flags, TIMER_ACTIVE);
			if (prev)
				prev->timer = p->timer;
			else
				tc->timer_list = p->timer;
		}
	}
}

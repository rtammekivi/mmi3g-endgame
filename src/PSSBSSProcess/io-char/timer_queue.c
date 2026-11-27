/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void timer_queue(TTYDEV *dev)
{
	TTYCTRL *tc = &ttyctrl;
	struct _itimer itime;

	if (!(dev->flags & TIMER_ACTIVE) && tc->timerid != -1) {
		atomic_set(&dev->flags, TIMER_ACTIVE);
		dev->timer = tc->timer_list;
		tc->timer_list = dev;
		if (dev->timer == NULL) {
			itime.nsec = itime.interval_nsec = 50000000;
			TimerSettime(tc->timerid, 0, &itime, NULL);
		}
	}
}


int timer_pending(TTYDEV *dev, unsigned flags)
{
	if (dev->un.tmrs
		&& ((dev->un.s.brk_tmr && !(flags & 1))
			|| (dev->un.s.dtr_tmr && !(flags & 4))
			|| (dev->un.s.spare_tmr && !(flags & 4))))
		return 1;
	return 0;
}

int timer_expire(TTYDEV *dev, unsigned flags)
{
	int status = 0;

	if (dev->un.tmrs) {
		if (dev->un.s.brk_tmr && !(flags & 1)) {
			dev->un.s.brk_tmr = 0;
			tto(dev, 2, 0x40);
			if (dev->waiting_devctl == NULL)
				atomic_clr(&dev->xflags, 8);
			else {
				atomic_set(&dev->power.flags, 0x1000);
				status |= 1;
			}
		}
		if (dev->un.s.dtr_tmr && !(flags & 4)) {
			dev->un.s.dtr_tmr = 0;
			tto(dev, 2, 0x11);
			if (dev->waiting_devctl == NULL)
				atomic_clr(&dev->xflags, 8);
			else {
				atomic_set(&dev->power.flags, 0x1000);
				status |= 1;
			}
		}
		if (dev->un.s.spare_tmr && !(flags & 4)) {
			dev->un.s.spare_tmr = 0;
			tto(dev, 2, 0x80);
			if (dev->waiting_devctl == NULL)
				atomic_clr(&dev->xflags, 8);
			else {
				atomic_set(&dev->power.flags, 0x1000);
				status |= 1;
			}
		}
		if (dev->un.s.tx_tmr && !(flags & 1))
			dev->un.s.tx_tmr = 0;
	}
	return status;
}

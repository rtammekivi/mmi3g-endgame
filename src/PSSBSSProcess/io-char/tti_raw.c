/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int tto_findchar(TTYBUF *bup, unsigned char c);
void timer_queue(TTYDEV *dev);

int tti_raw(TTYDEV *dev, int nbytes, int cnt, int min, int time, int timeout, int *done)
{
	TTYBUF *bup = &dev->ibuf;
	int treset = 0;

	dev->bcnt = dev->timeout = dev->timeout_reset = treset;
	if (dev->flags & EVENT_TIMEOUT) {
		atomic_clr(&dev->flags, EVENT_TIMEOUT);
		timeout = 0;
		time = 0;
		min = 0;
		*done = 1;
	}
	if (dev->c_cc[VFWD])
		min = nbytes;
	dev_lock(dev);
	if (dev->fwdcnt) {
		dev_unlock(dev);
		*done = 1;
		min = tto_findchar(&dev->ibuf, dev->fwd);
		if (nbytes < min)
			return nbytes;
		atomic_sub(&dev->fwdcnt, 1);
		return min;
	}
	if (*done) {
		dev_unlock(dev);
		nbytes = cnt + bup->cnt > nbytes ? nbytes - cnt : bup->cnt;
		return nbytes;
	}
	dev_unlock(dev);
	if (timeout == 0) {
		if (time > 0) {
			if (min == 0)
				timeout = time;
			else if (min > 0)
				treset = time;
		} else if (time == 0 && min == 0)
			*done = 1;
	} else if (time > 0)
		treset = time;
	if (min == 0)
		min = 1;
	if (treset)
		treset = treset * 2 + 1;
	if (timeout)
		timeout = timeout * 2 + 1;
	if (timeout || treset) {
		atomic_set(&dev->flags, TIMER_KEEP);
		timer_queue(dev);
	}
	dev_lock(dev);
	if (bup->cnt + cnt < min) {
		dev->bcnt = min - (bup->cnt + cnt);
		dev->timeout_reset = treset;
		dev->timeout = timeout;
		if (timeout)
			atomic_clr(&dev->flags, TIMER_KEEP);
	} else
		*done = 1;
	nbytes = cnt + bup->cnt > nbytes ? nbytes - cnt : bup->cnt;
	dev_unlock(dev);
	return nbytes;
}

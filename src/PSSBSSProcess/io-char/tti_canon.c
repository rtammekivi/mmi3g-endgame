/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int tti_edit(TTYDEV *dev, unsigned c) __asm__("FUN_0823a300");

int tti_canon(TTYDEV *dev, int nbytes, int *done)
{
	TTYBUF *cbp = &dev->cbuf;
	TTYBUF *bup = &dev->ibuf;
	struct intrspin *lk;
	unsigned char c;

	dev->bcnt = 0;
	{ void *x; __asm__ ("" : "=r" (x) : "X" (&&lkl)); }
	if (dev->flags & EVENT_TIMEOUT)
		atomic_clr(&dev->flags, EVENT_TIMEOUT);
	if (cbp->cnt) {
		*done = 1;
		goto out1;
	}
	dev_lock(dev);
	if (!bup->cnt)
		goto end;
lkl:
	lk = &ttyctrl.lock;
top:
	c = *bup->tail++;
	if (bup->tail >= bup->buff + bup->size)
		bup->tail = bup->buff;
	--bup->cnt;
	InterruptUnlock(lk);
	if (tti_edit(dev, c)) {
		*done = 1;
		goto out;
	}
	InterruptLock(lk);
	if (bup->cnt)
		goto top;
end:
	if (*done == 0)
		dev->bcnt = 1;
	dev_unlock(dev);
out1:
	__asm__ ("" : : "r" (nbytes));
out:
	__asm__ ("" : : "r" (nbytes), "r" (nbytes), "r" (cbp));
	nbytes = cbp->cnt > nbytes ? nbytes : cbp->cnt;
	return nbytes;
}

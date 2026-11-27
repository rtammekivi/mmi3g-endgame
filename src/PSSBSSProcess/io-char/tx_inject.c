/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void tx_inject(TTYDEV *dev, unsigned char c)
{
	TTYBUF *bup = &dev->obuf;

	InterruptLock(&ttyctrl.lock);
	if (--bup->tail < bup->buff)
		bup->tail = &bup->buff[bup->size - 1];
	*bup->tail = c;
	++bup->cnt;
	atomic_set(&dev->xflags, OSW_PAGED_OVERRIDE);
	InterruptUnlock(&ttyctrl.lock);
}


void timer_queue(TTYDEV *dev) __asm__("FUN_08232980");

void kick(TTYDEV *dev)
{
	unsigned mode = dev->power.pmd.cur_attr->drvprivate.flags;

	if (dev->obuf.cnt && !(dev->flags & OHW_PAGED) && (mode & PM_MODE_HW_TX)) {
		if (dev->flags & LOSES_TX_INTR)
			dev->un.s.tx_tmr = 3;
		if (tto(dev, TTO_DATA, 0))
			iochar_send_event(dev);
		if (dev->flags & LOSES_TX_INTR)
			timer_queue(dev);
	} else if (dev->xflags & OSW_PAGED_OVERRIDE) {
		tto(dev, TTO_DATA, 0);
	}
}

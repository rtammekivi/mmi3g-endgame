/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void flowctrl_set(TTYDEV *dev) __asm__("tti_page");

int FUN_082349c0(TTYDEV *dev, int c)
{
	switch (c) {
	case TTI_PARITY:
		atomic_set(&dev->eflags, 1);
		break;
	case TTI_FRAME:
		atomic_set(&dev->eflags, 2);
		break;
	case TTI_OVERRUN:
		atomic_set(&dev->eflags, 4);
		break;
	case TTI_BREAK:
		atomic_set(&dev->lflags, 16);
		break;
	case TTI_INTR:
		atomic_set(&dev->lflags, 32);
		break;
	default:
		return 0;
	}
	return 1;
}

int FUN_08234ae0(TTYDEV *dev, unsigned char c)
{
	TTYBUF *bup = &dev->ibuf;

	dev_lock(dev);
	if (bup->cnt < bup->size) {
		if (dev->fwd && dev->fwd == c)
			atomic_add(&dev->fwdcnt, 1);
		++bup->cnt;
		*bup->head++ = c;
		if (bup->head >= bup->buff + bup->size)
			bup->head = bup->buff;
		if (bup->cnt == 1)
			atomic_set(&dev->xflags, 4);
		dev_unlock(dev);
		flowctrl_set(dev);
		if (atomic_sub_value(&dev->bcnt, 1) == 1 || (dev->bcnt && dev->fwdcnt)
		    || bup->cnt >= dev->highwater || bup->cnt >= bup->size)
			atomic_set(&dev->flags, EVENT_READ);
		atomic_set(&dev->flags, EVENT_NOTIFY_INPUT);
	} else {
		dev_unlock(dev);
		atomic_set(&dev->eflags, 8);
		dev->oband_data |= 0x10;
		atomic_set(&dev->flags, OBAND_DATA);
		atomic_set(&dev->flags, EVENT_NOTIFY_OBAND);
	}
	return 1;
}

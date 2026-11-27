/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int drain_check(TTYDEV *dev, uintptr_t *cnt)
{
	if (dev->obuf.cnt == 0)
		return 1;
	if (cnt)
		*cnt = 1;
	return 0;
}

int tti_page(TTYDEV *dev)
{
	unsigned hw = dev->power.pmd.cur_attr->drvprivate.flags;
	int status = 0;

	if (dev->ibuf.cnt >= dev->highwater || (dev->power.flags & PWR_FLOW_PAGED)) {
		if ((dev->c_cflag & IHFLOW) && !(dev->flags & IHW_PAGED) && (hw & PM_MODE_HW_CTRL)) {
			atomic_set(&dev->flags, IHW_PAGED);
			tto(dev, TTO_CTRL, 0x20);
			if (dev->verbose > 2)
				atomic_set(&dev->eflags, 16);
			status = 1;
		}
		if ((dev->c_iflag & IXOFF) && !(dev->flags & ISW_PAGED) && (hw & PM_MODE_HW_TX)) {
			atomic_set(&dev->flags, ISW_PAGED);
			tx_inject(dev, dev->c_cc[VSTOP]);
			status |= tto(dev, TTO_DATA, 0);
			if (dev->verbose > 2) {
				status = 1;
				atomic_set(&dev->eflags, 16);
			}
		}
	}
	return status;
}

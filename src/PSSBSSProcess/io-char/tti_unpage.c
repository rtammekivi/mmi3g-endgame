/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void tti_unpage(TTYDEV *dev)
{
	unsigned hw = dev->power.pmd.cur_attr->drvprivate.flags;

	if ((dev->flags & IHW_PAGED) && dev->ibuf.cnt <= dev->highwater / 4 && !(dev->power.flags & PWR_FLOW_PAGED)) {
		if ((dev->c_cflag & IHFLOW) && (hw & PM_MODE_HW_CTRL)) {
			atomic_clr(&dev->flags, IHW_PAGED);
			if (dev->verbose > 2) {
				atomic_set(&dev->eflags, 16);
				iochar_send_event(dev);
			}
			tto(dev, TTO_CTRL, 0x22);
		}
		if ((dev->c_iflag & IXOFF) && (hw & PM_MODE_HW_TX)) {
			atomic_clr(&dev->flags, ISW_PAGED);
			if (dev->verbose > 2) {
				atomic_set(&dev->eflags, 16);
				iochar_send_event(dev);
			}
			tx_inject(dev, dev->c_cc[VSTART]);
			kick(dev);
		}
	}
}

/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

extern int pmd_lock_exclusive(pmd_attr_t *pmd) __asm__("FUN_0823b140");
extern int pmd_unlock_exclusive(pmd_attr_t *pmd) __asm__("FUN_0823b1e0");
void notify_waiting(resmgr_context_t *ctp, TTYDEV *dev, TTYWAIT **queue);
void timer_queue(TTYDEV *dev);

void check_drain(resmgr_context_t *ctp, TTYDEV *dev)
{
	uintptr_t cnt;
	unsigned hw = dev->power.pmd.cur_attr->drvprivate.flags;

	if ((dev->obuf.cnt == 0 && !(hw & PM_MODE_HW_TX)) || drain_check(dev, &cnt) == 1) {
		atomic_clr(&dev->flags, EVENT_DRAIN);
		if (dev->power.flags & PWR_WAITING_DRAIN) {
			atomic_clr(&dev->power.flags, PWR_WAITING_DRAIN);
			pmd_lock_exclusive(&dev->power.pmd);
			dev->power.pmd.setpower(&dev->power.pmd, 0);
			pmd_unlock_exclusive(&dev->power.pmd);
		}
		notify_waiting(ctp, dev, &dev->waiting_drain);
	} else {
		if (dev->un.s.drn_tmr == 0)
			dev->un.s.drn_tmr = cnt;
		timer_queue(dev);
	}
}

void notify_waiting(resmgr_context_t *ctp, TTYDEV *dev, TTYWAIT **queue)
{
	int rcvid = ctp->rcvid;
	TTYWAIT *wp, *last = NULL;

	while ((wp = *queue) != NULL && wp != last) {
		last = wp;
		ctp->rcvid = wp->rcvid;
		resmgr_msg_again(ctp, wp->rcvid);
	}
	ctp->rcvid = rcvid;
}

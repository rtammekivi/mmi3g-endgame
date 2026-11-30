/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <limits.h>
#include <unistd.h>
#include <sys/stat.h>
#include "iochar.h"

void unblock_all(resmgr_context_t *ctp, RESMGR_OCB_T *ocb);
int tcflush_dev(TTYDEV *dev, int queue);
int tte(resmgr_context_t *ctp, int code, unsigned flags, void *handle);
void timer_queue(TTYDEV *dev) __asm__("FUN_08232980");

int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;
	unsigned hw = dev->power.pmd.cur_attr->drvprivate.flags;
	int noio;
	unsigned cnt;

	iofunc_attr_lock(&dev->attr);
	unblock_all(ctp, ocb);
	iofunc_ocb_detach(ctp, ocb);
	noio = (ocb->ioflag & (_IO_FLAG_RD | _IO_FLAG_WR)) == 0;
	cnt = 0;
	if (dev->huppid && !(ocb->flags & 1))
		cnt++;
	if (!(ocb->flags & 1) && !noio && dev->attr.rcount <= cnt && dev->attr.wcount <= cnt) {
		if (dev->flags & ISAPTY) {
			TTYDEV *extra = dev->extra;
			TTYDEV *pdev;
			unsigned ev;

			pdev = (dev->flags & NOTTY) ? dev->extra : dev;
			dev_lock(dev);
			if ((pdev->c_cflag & (HUPCL | CLOCAL)) == HUPCL) {
				atomic_set(&extra->xflags, 2);
				ev = EVENT_SIGHUP;
				atomic_set(&extra->flags, ev);
				if (!(extra->flags & EVENT_QUEUED)) {
					ttyctrl.event_queue[ttyctrl.num_events++] = extra;
					atomic_set(&extra->flags, EVENT_QUEUED);
				}
			}
			dev_unlock(dev);
			iofunc_notify_trigger(extra->notify, INT_MAX, IOFUNC_NOTIFY_INPUT);
			iofunc_notify_trigger(extra->notify, INT_MAX, IOFUNC_NOTIFY_OUTPUT);
			iofunc_notify_trigger(extra->notify, INT_MAX, IOFUNC_NOTIFY_OBAND);
			tcflush_dev(extra, TCOFLUSH);
			tcflush_dev(dev, TCIFLUSH);
			tte(ctp, 0, 0, NULL);
			dev->timeout = 0;
			atomic_clr(&dev->flags, EVENT_TIMEOUT);
		} else {
			if ((dev->c_cflag & HUPCL) && (hw & PM_MODE_HW_CTRL) && dev->un.s.dtr_tmr == 0) {
				dev->un.s.dtr_tmr = 7;
				tto(dev, TTO_CTRL, 0x10);
				timer_queue(dev);
			}
			atomic_clr(&dev->xflags, 2);
			dev->timeout = 0;
			atomic_clr(&dev->flags, EVENT_TIMEOUT);
		}
	}
	if (ocb->flags & 1)
		dev->brkpgrp = dev->huppid = 0;
	if (dev->flags & ISAPTY) {
		TTYDEV *extra = dev->extra;

		if (*(unsigned *)&dev->attr.rcount == 0 && *(unsigned *)&extra->attr.rcount == 0) {
			extra->attr.mode = dev->attr.mode = S_IFCHR | 0666;
			extra->attr.uid = dev->attr.uid = getuid();
			extra->attr.gid = dev->attr.gid = getgid();
			atomic_set(&dev->xflags, 2);
			atomic_set(&extra->xflags, 2);
		}
	}
	iofunc_ocb_free(ocb);
	iofunc_attr_unlock(&dev->attr);
	return EOK;
}

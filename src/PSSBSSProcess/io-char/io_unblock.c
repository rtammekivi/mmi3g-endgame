/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int wait_remove(TTYWAIT **queue, int rcvid, int *offset);
void notify_waiting(resmgr_context_t *ctp, TTYDEV *dev, TTYWAIT **queue);
int tti_pty(TTYDEV *dev);

int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;
	int status, offset, nbytes;

	if (dev->waiting_read && (status = wait_remove(&dev->waiting_read, ctp->rcvid, NULL))) {
		if (status == 1) {
			dev->bcnt = dev->timeout = dev->timeout_reset = 0;
			notify_waiting(ctp, dev, &dev->waiting_read);
			tti_pty(dev);
		}
		return EINTR;
	}
	if (dev->waiting_write) {
		offset = 0;
		if ((status = wait_remove(&dev->waiting_write, ctp->rcvid, &offset))) {
			if (status == 1) {
				notify_waiting(ctp, dev, &dev->waiting_write);
				tti_pty(dev);
			}
			if ((nbytes = offset) <= 0)
				return EINTR;
			_IO_SET_WRITE_NBYTES(ctp, nbytes);
			ocb->attr->attr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME | IOFUNC_ATTR_DIRTY_TIME;
			return EOK;
		}
	}
	if (dev->waiting_drain && wait_remove(&dev->waiting_drain, ctp->rcvid, NULL))
		return EINTR;
	if (dev->waiting_devctl) {
		if (dev->xflags & 8) {
			if (dev->un.s.brk_tmr) {
				dev->un.s.brk_tmr = 0;
				tto(dev, TTO_CTRL, 0x40);
			} else if (dev->un.s.dtr_tmr) {
				dev->un.s.dtr_tmr = 0;
				tto(dev, TTO_CTRL, 0x11);
			} else if (dev->un.s.spare_tmr) {
				dev->un.s.spare_tmr = 0;
				tto(dev, TTO_CTRL, 0x80);
			}
			atomic_clr(&dev->xflags, 8);
		}
		if (wait_remove(&dev->waiting_devctl, ctp->rcvid, NULL))
			return EINTR;
	}
	if (dev->waiting_open && wait_remove(&dev->waiting_open, ctp->rcvid, NULL))
		return EINTR;
	slogf(6, 3, "io-char: io_unblock - Client not found on waiting lists for %s", dev->name);
	return EINTR;
}

int io_unblock_connect(resmgr_context_t *ctp, io_pulse_t *msg, TTYDEV *dev, void *reserved)
{
	if (dev->waiting_open && wait_remove(&dev->waiting_open, ctp->rcvid, NULL))
		return EINTR;
	slogf(6, 3, "io-char: io_unblock_connect - Client not found on waiting lists for %s", dev->name);
	return EINTR;
}

/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <signal.h>
#include <unistd.h>
#include "iochar.h"

int job(resmgr_context_t *ctp, TTYDEV *dev, struct _client_info *info, int signo);
int wait_remove(TTYWAIT **queue, int rcvid, int *offset);
int FUN_082358a0(resmgr_context_t *ctp, TTYWAIT **queue, struct _client_info *cinfo, int nonblock, TTYWAIT **wpp);
void FUN_08235b00(void *unused, TTYWAIT **queue);
TTYWAIT *wait_add(TTYWAIT **queue, resmgr_context_t *ctp, int offset);
int tti_canon(TTYDEV *dev, int nbytes, int *done) __asm__("FUN_082395a0");
int tti_raw(TTYDEV *dev, int nbytes, int cnt, int min, int time, int timeout, int *done);
void tti_unpage(TTYDEV *dev);
int iochar_pm_activate(TTYDEV *dev, unsigned flags);
extern int pmd_lock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b280");
extern int pmd_unlock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b320");

int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;
	TTYBUF *bup = &dev->ibuf;
	struct _client_info info;
	int nonblock;
	TTYWAIT *wp;
	int done;
	int status, n, parts;
	int count = 0;
	pmd_attr_t *pmd = &dev->power.pmd;
	unsigned char *tail;

	if ((status = iofunc_read_verify(ctp, msg, ocb, &nonblock)) != EOK)
		return status;
	if (msg->i.nbytes == 0)
		return EOK;
	if ((msg->i.xtype & _IO_XTYPE_MASK) > _IO_XTYPE_READCOND)
		return EINVAL;
	if ((status = ConnectClientInfo_r(ctp->info.scoid, &info, 0)) != EOK)
		return status;
	if (info.sid == dev->huppid && (info.flags & (_NTO_CI_BKGND_PGRP | _NTO_CI_STOPPED)) == _NTO_CI_BKGND_PGRP) {
		if ((status = job(ctp, dev, &info, SIGTTIN))) {
			wait_remove(&dev->waiting_read, ctp->rcvid, NULL);
			return status;
		}
	}
	if ((status = FUN_082358a0(ctp, &dev->waiting_read, &info, nonblock, &wp)) != EOK)
		return status;
	if (wp)
		count = wp->offset;
	done = nonblock;
	if ((msg->i.xtype & _IO_XTYPE_MASK) && !(dev->c_lflag & ICANON)) {
		struct _xtype_readcond *rc = (struct _xtype_readcond *)(&msg->i + 1);

		n = tti_raw(dev, msg->i.nbytes, count, rc->min, rc->time, rc->timeout, &done);
	} else if (dev->c_lflag & ICANON) {
		n = tti_canon(dev, msg->i.nbytes, &done);
		bup = &dev->cbuf;
	} else
		n = tti_raw(dev, msg->i.nbytes, count, dev->c_cc[VMIN], dev->c_cc[VTIME], 0, &done);
	if (n == 0 && (dev->xflags & 2)) {
		_IO_SET_READ_NBYTES(ctp, count);
		if (wp)
			FUN_08235b00(dev, &dev->waiting_read);
		return EOK;
	}
	if (n == 0) {
		pmd_lock_shared_x(pmd);
		iochar_pm_activate(dev, PM_MODE_HW_RX);
		pmd_unlock_shared_x(pmd);
	}
	if (n) {
		int len = bup->buff + bup->size - bup->tail;

		if (n > len) {
			SETIOV(&ctp->iov[0], bup->tail, len);
			SETIOV(&ctp->iov[1], bup->buff, n - len);
			parts = 2;
			tail = bup->buff + (n - len);
		} else {
			SETIOV(&ctp->iov[0], bup->tail, n);
			parts = 1;
			if (len == n)
				tail = bup->buff;
			else
				tail = bup->tail + n;
		}
		if (resmgr_msgwritev(ctp, ctp->iov, parts, count) == -1)
			return errno;
		dev_lock(dev);
		bup->tail = tail;
		if ((bup->cnt -= n) == 0 && (dev->c_lflag & ICANON))
			bup->head = bup->tail = bup->buff;
		dev_unlock(dev);
		count += n;
		if ((dev->flags & ISAPTY) && dev->extra->obuf.cnt > 0)
			kick(dev->extra);
		tti_unpage(dev);
	}
	if (count < msg->i.nbytes) {
		if (done) {
			msg->i.nbytes = count;
			if (count == 0 && nonblock) {
				if (wp)
					FUN_08235b00(dev, &dev->waiting_read);
				return EAGAIN;
			}
		} else {
			if (wp)
				wp->offset = count;
			else
				wait_add(&dev->waiting_read, ctp, n);
			return _RESMGR_NOREPLY;
		}
	}
	if (wp)
		FUN_08235b00(dev, &dev->waiting_read);
	if (_IO_SET_READ_NBYTES(ctp, msg->i.nbytes))
		ocb->attr->attr.flags |= IOFUNC_ATTR_ATIME | IOFUNC_ATTR_DIRTY_TIME;
	return EOK;
}

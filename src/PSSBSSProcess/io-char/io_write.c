/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include "iochar.h"

int job(resmgr_context_t *ctp, TTYDEV *dev, struct _client_info *info, int signo);
int wait_remove(TTYWAIT **queue, int rcvid, int *offset);
int FUN_082358a0(resmgr_context_t *ctp, TTYWAIT **queue, struct _client_info *cinfo, int nonblock, TTYWAIT **wpp);
void FUN_08235b00(void *unused, TTYWAIT **queue);
TTYWAIT *wait_add(TTYWAIT **queue, resmgr_context_t *ctp, int offset);
int iochar_pm_activate(TTYDEV *dev, unsigned flags);
extern int pmd_lock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b280");
extern int pmd_unlock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b320");

int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;
	TTYBUF *bup = &dev->obuf;
	struct _client_info info;
	int nonblock;
	TTYWAIT *wp;
	int status, n, parts, len, i, size, off;
	int cnt = 0;
	pmd_attr_t *pmd = &dev->power.pmd;
	unsigned char *head, *end, *src;

	if ((status = iofunc_write_verify(ctp, msg, ocb, &nonblock)) != EOK)
		return status;
	if (msg->i.nbytes == 0)
		return EOK;
	if (dev->c_lflag & TOSTOP) {
		if ((status = ConnectClientInfo_r(ctp->info.scoid, &info, 0)) != EOK)
			return status;
		if (info.sid == dev->huppid && (info.flags & (_NTO_CI_BKGND_PGRP | _NTO_CI_STOPPED)) == _NTO_CI_BKGND_PGRP) {
			if ((status = job(ctp, dev, &info, SIGTTOU))) {
				if (status == ERESTART || (info.flags & 8)) {
					wait_remove(&dev->waiting_write, ctp->rcvid, NULL);
					return status;
				}
			}
		}
	}
	if ((status = FUN_082358a0(ctp, &dev->waiting_write, (dev->c_lflag & TOSTOP) ? &info : NULL, nonblock, &wp)) != EOK)
		return status;
	if (dev->xflags & 2) {
		if (wp)
			FUN_08235b00(dev, &dev->waiting_write);
		return EIO;
	}
	if ((dev->flags & ISAPTY) && (dev->flags & NOTTY) && dev->extra->attr.rcount <= (dev->huppid ? 1 : 0)) {
		if (nonblock) {
			if (wp)
				FUN_08235b00(dev, &dev->waiting_write);
			return EAGAIN;
		}
		if (!wp)
			wait_add(&dev->waiting_write, ctp, 0);
		return _RESMGR_NOREPLY;
	}
	pmd_lock_shared_x(pmd);
	if ((status = iochar_pm_activate(dev, PM_MODE_HW_TX)) != EOK) {
		if (status == EAGAIN && nonblock) {
			pmd_unlock_shared_x(pmd);
			return EAGAIN;
		}
		if (!wp)
			wait_add(&dev->waiting_write, ctp, 0);
		pmd_unlock_shared_x(pmd);
		return _RESMGR_NOREPLY;
	}
	pmd_unlock_shared_x(pmd);
	if (dev->xflags & 8) {
		if (!wp)
			wait_add(&dev->waiting_write, ctp, 0);
		return _RESMGR_NOREPLY;
	}
	if (wp)
		cnt = wp->offset;
	n = bup->size - bup->cnt - OBUF_SAFETY;
	if (n < 0)
		n = 0;
	else if (n > msg->i.nbytes - cnt)
		n = msg->i.nbytes - cnt;
	end = bup->buff + bup->size;
	size = end - bup->head;
	if (n > size) {
		SETIOV(&ctp->iov[0], bup->head, size);
		SETIOV(&ctp->iov[1], bup->buff, n - size);
		parts = 2;
	} else {
		SETIOV(&ctp->iov[0], bup->head, n);
		parts = 1;
	}
	if (n) {
		if (n <= ctp->info.msglen - (ctp->offset + (off = cnt + sizeof(msg->i)))) {
			src = (unsigned char *)ctp->msg;
			src += ctp->offset;
			src += off;
			for (i = 0; i < parts; i++) {
				memcpy(ctp->iov[i].iov_base, src, ctp->iov[i].iov_len);
				src += ctp->iov[i].iov_len;
			}
		} else if (resmgr_msgreadv(ctp, ctp->iov, parts, cnt + sizeof(msg->i)) == -1) {
			if (wp)
				FUN_08235b00(dev, &dev->waiting_write);
			return errno;
		}
	}
	len = n;
	head = bup->head + len;
	if (head >= end)
		head -= bup->size;
	dev_lock(dev);
	bup->head = head;
	bup->cnt += n;
	dev_unlock(dev);
	if (len < msg->i.nbytes - cnt) {
		if (nonblock)
			msg->i.nbytes = len;
		else {
			if (wp)
				wp->offset += len;
			else
				wait_add(&dev->waiting_write, ctp, len);
			kick(dev);
			return _RESMGR_NOREPLY;
		}
	}
	if (wp)
		FUN_08235b00(dev, &dev->waiting_write);
	kick(dev);
	if (_IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes))
		ocb->attr->attr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME | IOFUNC_ATTR_DIRTY_TIME;
	else if (nonblock)
		return EAGAIN;
	return EOK;
}

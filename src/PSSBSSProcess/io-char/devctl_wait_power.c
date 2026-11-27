/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int FUN_082358a0(resmgr_context_t *ctp, TTYWAIT **queue, int offset, int nonblock, TTYWAIT **wpp);
TTYWAIT *wait_add(TTYWAIT **queue, resmgr_context_t *ctp, int offset);
void FUN_08235b00(TTYDEV *dev, TTYWAIT **queue);
int wait_remove(TTYWAIT **queue, int rcvid, int x);
int io_chkpower(TTYDEV *dev, uint32_t drvflag) __asm__("iochar_pm_activate");
void timer_queue(TTYDEV *dev);
int pmd_lock_shared(pmd_attr_t *pmd) __asm__("FUN_0823b280");
int pmd_unlock_shared(pmd_attr_t *pmd) __asm__("FUN_0823b320");

int devctl_wait_power(resmgr_context_t *ctp, TTYDEV *dev, int nonblock, uint32_t drvflag)
{
	TTYWAIT *wp;
	pmd_attr_t *pmd = &dev->power.pmd;
	int status;
	int ret;

	if ((ret = FUN_082358a0(ctp, &dev->waiting_devctl, 0, nonblock, &wp)) != 0)
		return ret;
	pmd_lock_shared(pmd);
	if ((status = io_chkpower(dev, drvflag)) != EOK) {
		if (status == EAGAIN && nonblock) {
			pmd_unlock_shared(pmd);
			return status;
		}
		if (wp == NULL)
			wait_add(&dev->waiting_devctl, ctp, 0);
		pmd_unlock_shared(pmd);
		return _RESMGR_NOREPLY;
	}
	pmd_unlock_shared(pmd);
	if (wp)
		FUN_08235b00(dev, &dev->waiting_devctl);
	return EOK;
}

int wait_drain(resmgr_context_t *ctp, TTYDEV *dev)
{
	TTYWAIT *wp;
	uintptr_t cnt = 0;
	int status;

	if ((status = FUN_082358a0(ctp, &dev->waiting_drain, 0, 0, &wp)) != 0)
		return status;
	if (!drain_check(dev, &cnt) || dev->un.s.drn_tmr) {
		if (wp == NULL) {
			wait_add(&dev->waiting_drain, ctp, 0);
			if (drain_check(dev, &cnt) && !dev->un.s.drn_tmr) {
				wait_remove(&dev->waiting_drain, ctp->rcvid, 0);
				return EOK;
			}
		}
		if (!dev->un.s.drn_tmr) {
			dev->un.s.drn_tmr = cnt;
			timer_queue(dev);
		}
		return _RESMGR_NOREPLY;
	}
	if (wp)
		FUN_08235b00(dev, &dev->waiting_drain);
	return EOK;
}

void set_fwd(TTYDEV *dev, unsigned char c)
{
	TTYBUF *bup = &dev->ibuf;
	unsigned char *cp = bup->tail;
	int i, n;

	if (c == dev->fwd)
		return;
	dev_lock(dev);
	n = bup->cnt;
	dev->fwd = c;
	dev_unlock(dev);
	if (c == 0) {
		dev->fwdcnt = 0;
		return;
	}
	for (i = 0; i < n; ++i) {
		if (*cp == c)
			atomic_add(&dev->fwdcnt, 1);
		if (++cp >= bup->buff + bup->size)
			cp = bup->buff;
	}
}

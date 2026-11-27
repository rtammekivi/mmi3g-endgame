/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"
#include <sys/dispatch.h>

extern void pmd_handler_x(pmd_attr_t *pmd) __asm__("FUN_0823b5c0");
extern int pmd_confirm_x(void *pmd, int status) __asm__("FUN_0823b4e0");
extern int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08239700");

int iochar_pm_pulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
	TTYDEV *dev;
	pmd_attr_t *pmd;

	if (ctp->info.pid == getpid()) {
		dev = ctp->msg->pulse.value.sival_ptr;
		pmd = &dev->power.pmd;
		if (pmd == NULL) {
			errno = EINVAL;
			return -1;
		}
		pmd_handler_x(pmd);
	}
	return 0;
}

int iochar_pm_confirm(void *pmd)
{
	pmd_confirm_x(pmd, 0);
	return 0;
}

void unblock_waiting(resmgr_context_t *ctp, RESMGR_OCB_T *ocb, TTYWAIT **queue)
{
	TTYWAIT *wp, *prev = (TTYWAIT *)queue;
	io_pulse_t msg;
	int rcvid;

	for (wp = *queue; wp; prev = wp, wp = wp->next) {
		if (wp->scoid == ctp->info.scoid && wp->coid == ctp->info.coid) {
			rcvid = ctp->rcvid;
			ctp->rcvid = wp->rcvid;
			if (io_unblock(ctp, &msg, ocb) != _RESMGR_NOREPLY) {
				MsgError(ctp->rcvid, EBADF);
				wp = prev;
			}
			ctp->rcvid = rcvid;
		}
	}
}

void unblock_all(resmgr_context_t *ctp, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;

	unblock_waiting(ctp, ocb, &dev->waiting_read);
	unblock_waiting(ctp, ocb, &dev->waiting_write);
	unblock_waiting(ctp, ocb, &dev->waiting_drain);
	unblock_waiting(ctp, ocb, &dev->waiting_open);
	unblock_waiting(ctp, ocb, &dev->waiting_devctl);
}

int io_close_dup(resmgr_context_t *ctp, io_close_t *msg, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;

	iofunc_attr_lock(&dev->attr);
	unblock_all(ctp, ocb);
	iofunc_notify_remove(ctp, dev->notify);
	iofunc_attr_unlock(&dev->attr);
	return EOK;
}

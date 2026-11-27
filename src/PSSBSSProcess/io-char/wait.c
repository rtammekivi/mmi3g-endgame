/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

TTYWAIT *wait_add(TTYWAIT **queue, resmgr_context_t *ctp, int offset);

void FUN_08235840(TTYWAIT **queue, TTYWAIT *wp)
{
	TTYWAIT *p;

	p = *queue;
	if (p == wp && p->next == NULL)
		return;
	while (p->next != NULL)
		p = p->next;
	if (*queue == wp) {
		*queue = wp->next;
		wp->next = NULL;
	}
	p->next = wp;
}

int FUN_082358a0(resmgr_context_t *ctp, TTYWAIT **queue, struct _client_info *cinfo, int nonblock, TTYWAIT **wpp)
{
	struct _client_info info;
	int found = 0;
	TTYWAIT *wp, *first = NULL;

	*wpp = NULL;
	for (wp = *queue; wp != NULL; wp = *queue) {
		int status;

		if (first == wp) {
			wp = NULL;
			break;
		}
		if (first == NULL)
			first = wp;
		if (wp->rcvid == ctp->rcvid) {
			found = 1;
			if (cinfo)
				info = *cinfo;
			else if ((status = ConnectClientInfo_r(wp->scoid, &info, 0)) != EOK)
				return status;
		} else if ((status = ConnectClientInfo_r(wp->scoid, &info, 0)) != EOK)
			return status;
		if (!(info.flags & _NTO_CI_STOPPED))
			break;
		FUN_08235840(queue, wp);
	}
	if (*queue != NULL && !found && wp != NULL) {
		if (nonblock)
			return EAGAIN;
		wait_add(queue, ctp, 0);
		return _RESMGR_NOREPLY;
	}
	if (found == 1 && (wp == NULL || wp->rcvid != ctp->rcvid))
		return _RESMGR_NOREPLY;
	*wpp = wp;
	return EOK;
}

int wait_remove(TTYWAIT **queue, int rcvid, int *offset)
{
	TTYWAIT *wp, *prev;
	int ret = 0;

	if ((prev = (TTYWAIT *)queue) == NULL) {
		errno = EINVAL;
		return -1;
	}
	for (wp = *queue; wp != NULL; ) {
		if (wp->rcvid == rcvid) {
			if (offset)
				*offset = wp->offset;
			ret = wp == *queue ? 1 : 2;
			InterruptLock(&ttyctrl.lock);
			prev->next = wp->next;
			InterruptUnlock(&ttyctrl.lock);
			_sfree(wp, sizeof *wp);
			wp = prev->next;
		} else {
			prev = wp;
			wp = wp->next;
		}
	}
	return ret;
}

void FUN_08235b00(void *unused, TTYWAIT **queue)
{
	TTYWAIT *wp = *queue;

	InterruptLock(&ttyctrl.lock);
	*queue = wp->next;
	InterruptUnlock(&ttyctrl.lock);
	_sfree(wp, sizeof *wp);
}

TTYWAIT *wait_add(TTYWAIT **queue, resmgr_context_t *ctp, int offset)
{
	TTYWAIT *wp;

	if ((wp = _smalloc(sizeof *wp)) == NULL)
		return NULL;
	wp->next = NULL;
	wp->rcvid = ctp->rcvid;
	wp->scoid = ctp->info.scoid;
	wp->coid = ctp->info.coid;
	wp->offset = offset;
	InterruptLock(&ttyctrl.lock);
	if (*queue == NULL) {
		*queue = wp;
		InterruptUnlock(&ttyctrl.lock);
	} else {
		InterruptUnlock(&ttyctrl.lock);
		FUN_08235840(queue, wp);
	}
	return wp;
}

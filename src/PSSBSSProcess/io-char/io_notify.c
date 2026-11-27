/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int io_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	TTYDEV *dev = ocb->attr;
	struct _client_info info;
	int cnt[3];
	int armed = 0;
	int trig = 0;
	int status;
	int n;

	if ((status = ConnectClientInfo_r(ctp->info.scoid, &info, 0)) != EOK)
		return status;

	n = (!(dev->c_lflag & ICANON) && dev->c_cc[VMIN] > 1) ? dev->c_cc[VMIN] : 1;

	if (dev->ibuf.cnt >= n && (info.sid != dev->huppid || !(info.flags & _NTO_CI_BKGND_PGRP)))
		trig |= _NOTIFY_COND_INPUT;

	if (dev->obuf.size - dev->obuf.cnt > OBUF_SAFETY)
		trig |= _NOTIFY_COND_OUTPUT;

	if (dev->flags & ISAPTY) {
		if (!(dev->xflags & 2)) {
			if (dev->extra->attr.rcount == 0)
				trig &= ~_NOTIFY_COND_OUTPUT;
			if (dev->extra->attr.wcount == 0)
				trig &= ~_NOTIFY_COND_INPUT;
		} else
			trig |= _NOTIFY_COND_MASK & ~_NOTIFY_COND_EXTEN;
	}

	cnt[0] = n;
	cnt[1] = 1;
	cnt[2] = 1;
	status = iofunc_notify(ctp, msg, dev->notify, trig, cnt, &armed);

	if ((dev->flags & ISAPTY) && dev->extra->attr.rcount == 0 && dev->extra->attr.wcount == 0 && !(dev->xflags & 2))
		return status;

	if (armed) {
		armed = dev->ibuf.cnt;
		if (armed && armed >= dev->notify[IOFUNC_NOTIFY_INPUT].cnt
		 && (info.sid != dev->huppid || !(info.flags & _NTO_CI_BKGND_PGRP)))
			iofunc_notify_trigger(dev->notify, armed, IOFUNC_NOTIFY_INPUT);
		armed = dev->obuf.size - dev->obuf.cnt - OBUF_SAFETY;
		if (armed >= dev->notify[IOFUNC_NOTIFY_OUTPUT].cnt)
			iofunc_notify_trigger(dev->notify, armed, IOFUNC_NOTIFY_OUTPUT);
	}
	return status;
}

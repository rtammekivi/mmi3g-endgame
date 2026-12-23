/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <limits.h>
#include "../PSSBSSProcess/io-char/iochar.h"

int tto_clients(TTYDEV *dev)
{
	TTYBUF *bup = &dev->obuf;
	int status = 0;

	if (dev->notify[1].cnt < bup->size - bup->cnt) {
		dev->notify[1].cnt = INT_MAX;
		atomic_set(&dev->flags, EVENT_NOTIFY_OUTPUT);
		status = 1;
	}
	if (dev->waiting_drain && bup->cnt == 0 && dev->un.s.drn_tmr == 0) {
		atomic_set(&dev->flags, EVENT_DRAIN);
		status = 1;
	}
	if (dev->waiting_write && bup->cnt < bup->size / 4) {
		atomic_set(&dev->flags, EVENT_WRITE);
		status = 1;
	}
	return status;
}

/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <limits.h>
#include "iochar.h"

int tto_checkclients(TTYDEV *dev)
{
	TTYBUF *bup = &dev->obuf;
	unsigned hw = dev->power.pmd.cur_attr->drvprivate.flags;
	pmd_attr_t *pmd = &dev->power.pmd;
	int status = 0;
	int trans;

	if (pmd->cur_attr->mode == pmd->new_attr->mode && pmd->cur_flags == pmd->new_flags)
		trans = 0;
	else
		trans = 1;

	if (dev->waiting_drain && bup->cnt == 0) {
		atomic_set(&dev->flags, EVENT_DRAIN);
		status = 1;
	}
	if (dev->notify[1].cnt < bup->size - bup->cnt) {
		dev->notify[1].cnt = INT_MAX;
		atomic_set(&dev->flags, EVENT_NOTIFY_OUTPUT);
		status = 1;
	}
	if ((hw & PM_MODE_HW_TX) && !trans && dev->waiting_write && bup->cnt < bup->size / 4) {
		atomic_set(&dev->flags, EVENT_WRITE);
		status = 1;
	}
	return status;
}

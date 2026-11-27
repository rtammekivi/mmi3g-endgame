/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int pstore_close(ps_objid_t *objid, TTYPSTORE *ps) __asm__("FUN_08239ee0");

int pstore_delete(TTYDEV *dev)
{
	int ret;

	if (dev->power.pschar == NULL)
		return -1;
	ret = pstore_close(&dev->power.psid, dev->power.pschar);
	if (dev->power.init_flags & PWR_INIT_DRVPSTORE) {
		if (dev->power.psdev == NULL)
			return -1;
		ret |= pstore_close(&dev->power.psid, dev->power.psdev);
	}
	return ret;
}

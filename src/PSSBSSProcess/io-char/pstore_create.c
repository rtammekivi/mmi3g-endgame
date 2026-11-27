/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

ps_handle_t *pstore_open(ps_objid_t *objid, TTYPSTORE *ps) __asm__("FUN_08239e20");
int pstore_close(ps_objid_t *objid, TTYPSTORE *ps) __asm__("FUN_08239ee0");

int pstore_create(TTYDEV *dev)
{
	if (dev->power.pschar == NULL)
		return -1;
	if ((dev->power.pschar->hdl = pstore_open(&dev->power.psid, dev->power.pschar)) == NULL)
		return -1;
	if (dev->power.init_flags & PWR_INIT_DRVPSTORE) {
		if (dev->power.psdev == NULL)
			return -1;
		if ((dev->power.psdev->hdl = pstore_open(&dev->power.psid, dev->power.psdev)) == NULL) {
			pstore_close(&dev->power.psid, dev->power.pschar);
			return -1;
		}
	}
	return 0;
}

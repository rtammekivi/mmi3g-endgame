/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <string.h>
#include "iochar.h"

extern int ps_obj_loadable_x(ps_handle_t *hdl, unsigned flags) __asm__("FUN_0823c0c0");
extern int ps_obj_load_x(ps_handle_t *hdl, void *buffer, size_t size, unsigned flags) __asm__("FUN_0823bfc0");

int pstore_restore_state(TTYDEV *dev)
{
	int n;
	TTYPSTORE *ps;
	ps_handle_t *hdl;

	if ((ps = dev->power.pschar) == NULL || (hdl = ps->hdl) == NULL)
		return -1;
	if (ps_obj_loadable_x(hdl, 0) == 0) {
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: ps_obj_loadable for %s = loadable", dev->name);
	} else {
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: ps_obj_loadable for %s = NOT loadable", dev->name);
		return -1;
	}
	n = ps_obj_load_x(dev->power.pschar->hdl, dev->power.pschar->data, dev->power.pschar->size, 0);
	if (n != dev->power.pschar->size) {
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: pstore_restore_state: ps_obj_load for %s = %d: %s", dev->name, n, strerror(errno));
		return -1;
	}
	if (dev->verbose > 4)
		slogf(6, 3, "io-char: pstore_restore_state: ps_obj_load for %s = %d bytes", dev->name, n);
	pstore_set(dev, dev->power.pschar->data);
	if (!(dev->power.init_flags & PWR_INIT_DRVPSTORE))
		return 0;
	if ((ps = dev->power.psdev) == NULL || (hdl = ps->hdl) == NULL)
		return -1;
	if (ps_obj_loadable_x(hdl, 0) == 0) {
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: ps_obj_loadable for %s = loadable", dev->name);
	} else {
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: ps_obj_loadable for %s = NOT loadable", dev->name);
		return -1;
	}
	n = ps_obj_load_x(dev->power.psdev->hdl, dev->power.psdev->data, dev->power.psdev->size, 0);
	if (n == dev->power.psdev->size) {
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: pstore_restore_state: ps_obj_load for %s = %d bytes", dev->name, n);
	} else {
		if (dev->verbose > 4)
			slogf(6, 3, "io-cahr: pstore_restore_state: ps_obj_load for %s = %d: %s", dev->name, n, strerror(errno));
		return -1;
	}
	return 0;
}

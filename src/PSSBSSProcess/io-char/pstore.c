/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <string.h>
#include "iochar.h"

extern ps_handle_t *ps_obj_open_x(ps_objid_t *objid, uint32_t instance, size_t size, void *options, unsigned flags) __asm__("FUN_0823c280");
extern int ps_obj_close_x(ps_handle_t *hdl, unsigned flags) __asm__("FUN_0823bda0");
extern int ps_obj_unlink_x(ps_objid_t *objid, uint32_t instance, unsigned flags) __asm__("FUN_0823c3e0");

ps_handle_t *pstore_open(ps_objid_t *objid, TTYPSTORE *ps)
{
	ps_handle_t *hdl;

	if (ps == NULL)
		return NULL;
	if ((hdl = ps_obj_open_x(objid, ps->instance, ps->size, NULL, 0)) == NULL) {
		if (errno == ESRCH)
			slogf(6, 3, "io-char: ps_obj_open: No persistent storage manager running");
		else
			slogf(6, 3, "io-char: ps_obj_open: errno = %s", strerror(errno));
	}
	return hdl;
}

int pstore_close(ps_objid_t *objid, TTYPSTORE *ps)
{
	if (ps->hdl) {
		if (ps_obj_close_x(ps->hdl, 0) == -1)
			return -1;
		if (ps_obj_unlink_x(objid, ps->instance, 0) == -1)
			return -1;
	}
	return 0;
}

void pstore_get(TTYDEV *dev, PSDATA *ps)
{
	ps->c_cflag = dev->c_cflag;
	ps->c_iflag = dev->c_iflag;
	ps->c_lflag = dev->c_lflag;
	ps->c_oflag = dev->c_oflag;
	memcpy(ps->c_cc, dev->c_cc, sizeof ps->c_cc);
	ps->baud = dev->baud;
}

void pstore_set(TTYDEV *dev, PSDATA *ps)
{
	dev->c_cflag = ps->c_cflag;
	dev->c_iflag = ps->c_iflag;
	dev->c_lflag = ps->c_lflag;
	dev->c_oflag = ps->c_oflag;
	memcpy(dev->c_cc, ps->c_cc, sizeof dev->c_cc);
	dev->baud = ps->baud;
}

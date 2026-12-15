/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int drain_check(TTYDEV *dev, uintptr_t *cnt)
{
	if (dev->obuf.cnt == 0)
		return 1;
	if (cnt)
		*cnt = 1;
	return 0;
}

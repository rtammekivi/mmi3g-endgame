/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "../PSSBSSProcess/io-char/iochar.h"

int tto_getchar(TTYDEV *dev)
{
	TTYBUF *bup = &dev->obuf;
	unsigned char c;

	c = *bup->tail;
	if (dev->c_oflag & OPOST) {
		if (c == '\r' && (dev->c_oflag & OCRNL))
			c = '\n';
		if (c == '\n' && (dev->c_oflag & ONLCR) && !(dev->flags & NL_INSERT)) {
			c = '\r';
			atomic_set(&dev->flags, NL_INSERT);
			return c;
		}
	}
	atomic_clr(&dev->flags, NL_INSERT);
	if (++bup->tail >= bup->buff + bup->size)
		bup->tail = bup->buff;
	--bup->cnt;
	return c;
}

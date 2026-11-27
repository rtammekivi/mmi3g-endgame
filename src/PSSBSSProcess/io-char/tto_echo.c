/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void tto_putc(TTYDEV *dev, int c)
{
	TTYBUF *bup = &dev->obuf;

	dev_lock(dev);
	if (bup->cnt < bup->size) {
		*bup->head = c;
		if (++bup->head >= bup->buff + bup->size)
			bup->head = bup->buff;
		++bup->cnt;
	}
	dev_unlock(dev);
}

int tto_echo(TTYDEV *dev, unsigned c)
{
	if ((dev->c_lflag & ECHOCTL) && (c < ' ' || c == 0x7f)) {
		tto_putc(dev, '^');
		tto_putc(dev, c ^ 0x40);
		return 2;
	}
	tto_putc(dev, c);
	return 1;
}

int tto_erase(TTYDEV *dev, unsigned c)
{
	tto_putc(dev, '\b');
	if ((dev->c_lflag & ECHOCTL) && (c < ' ' || c == 0x7f)) {
		tto_putc(dev, '\b');
		return 2;
	}
	return 1;
}

void tto_kill(TTYDEV *dev, TTYBUF *bup, unsigned c)
{
	int i, n;

	if ((dev->c_lflag & (IEXTEN | ECHOKE)) != (IEXTEN | ECHOKE)) {
		if ((dev->c_lflag & ECHO) && c) {
			tto_echo(dev, c);
			kick(dev);
		}
		if (dev->c_lflag & ECHOK) {
			tto_putc(dev, '\n');
			kick(dev);
		}
	} else if ((dev->c_lflag & ECHO) && bup->head != bup->buff) {
		for (i = bup->tail - bup->buff; i--; )
			tto_erase(dev, bup->buff[i]);
		n = bup->head - bup->buff;
		for (i = n; i--; ) {
			if ((dev->c_lflag & ECHOCTL) && (bup->buff[i] < ' ' || bup->buff[i] == 0x7f)) {
				tto_putc(dev, ' ');
				n++;
			}
			tto_putc(dev, ' ');
		}
		while (n--)
			tto_putc(dev, '\b');
		kick(dev);
	}
}

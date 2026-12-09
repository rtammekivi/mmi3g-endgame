/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <atomic.h>
#include "iochar.h"

void tto_putc(TTYDEV *dev, int c);
int tto_echo(TTYDEV *dev, unsigned c);
int tto_erase(TTYDEV *dev, unsigned c);
void tto_kill(TTYDEV *dev, TTYBUF *bup, unsigned c);

int tti_edit(TTYDEV *dev, unsigned c)
{
	TTYBUF *bup = &dev->cbuf;
	unsigned char *p;
	int n, w, x;
	int eol = 0;
	{ void *x; __asm__ ("" : "=r" (x) : "X" (&&wl)); }

	if (dev->flags & LITERAL) {
		atomic_clr(&dev->flags, LITERAL);
		goto insert;
	}
	if (dev->flags & EDIT_PREFIX) {
		atomic_clr(&dev->flags, EDIT_PREFIX);
		if (c == 0)
			return 0;
		if (c == dev->c_cc[VLEFT]) {
			if (bup->tail > bup->buff) {
				c = *--bup->tail;
				if (dev->c_lflag & ECHO) {
					tto_erase(dev, c);
					kick(dev);
				}
			}
			return 0;
		}
		if (c == dev->c_cc[VRIGHT]) {
			if (bup->tail < bup->head) {
				c = *bup->tail++;
				if (dev->c_lflag & ECHO) {
					tto_echo(dev, c);
					kick(dev);
				}
			}
			return 0;
		}
		if (c == dev->c_cc[VHOME]) {
			if (dev->c_lflag & ECHO) {
				for (n = bup->tail - bup->buff; n--; )
					tto_erase(dev, *--bup->tail);
				kick(dev);
			}
			bup->tail = bup->buff;
			return 0;
		}
		if (c == dev->c_cc[VEND]) {
			n = bup->head - bup->tail;
			if (dev->c_lflag & ECHO) {
				while (n--)
					tto_echo(dev, *bup->tail++);
				kick(dev);
			} else
				bup->tail += n;
			return 0;
		}
		if (c == dev->c_cc[VDEL]) {
del:
			if ((n = bup->head - bup->tail) > 0) {
				w = 0;
wl:
				if ((dev->c_lflag & ECHOCTL) && (*bup->tail < ' ' || *bup->tail == 0x7f))
					w = 1;
				for (p = bup->tail + 1; p < bup->head; p++)
					p[-1] = *p;
				--bup->head;
				if (dev->c_lflag & ECHO) {
					for (n = bup->head - bup->tail, p = bup->tail; n--; )
						tto_echo(dev, *p++);
					tto_putc(dev, ' ');
					if (w) {
						tto_putc(dev, ' ');
						tto_erase(dev, ' ');
					}
					tto_erase(dev, ' ');
					for (n = bup->head - bup->tail; n--; )
						tto_erase(dev, bup->tail[n]);
					kick(dev);
				}
			}
			return 0;
		}
		if (c == dev->c_cc[VINS]) {
			atomic_toggle(&dev->flags, EDIT_INSERT);
			return 0;
		}
		if (c == dev->c_cc[VUP] || c == dev->c_cc[VDOWN]) {
			tto_kill(dev, bup, 0);
			bup->buff[0] = 0x9b;
			bup->buff[1] = (c == dev->c_cc[VUP]) ? 'A' : 'B';
			bup->tail = bup->buff;
			bup->head = bup->buff + 2;
			bup->cnt = 2;
			return 1;
		}
		return 0;
	}
	if (c && (dev->c_lflag & IEXTEN)) {
		if (c == dev->c_cc[VPREFIX + dev->prefix_cnt]) {
			if (++dev->prefix_cnt == 4 || dev->c_cc[VPREFIX + dev->prefix_cnt] == 0) {
				atomic_set(&dev->flags, EDIT_PREFIX);
				dev->prefix_cnt = 0;
			}
			return 0;
		}
		if (c == dev->c_cc[VLNEXT]) {
			atomic_set(&dev->flags, LITERAL);
			return 0;
		}
	}
	dev->prefix_cnt = 0;
	if (c) {
		if (c == dev->c_cc[VERASE]) {
			if (bup->tail == bup->head && bup->tail > bup->buff) {
				bup->head = bup->tail = bup->tail - 1;
				if ((dev->c_lflag & (ECHO | ECHOE)) == (ECHO | ECHOE)) {
					n = tto_erase(dev, *bup->tail);
					tto_echo(dev, ' ');
					if (n > 1) {
						tto_echo(dev, ' ');
						tto_erase(dev, ' ');
					}
					tto_erase(dev, ' ');
				}
				kick(dev);
			} else if (bup->tail > bup->buff) {
				c = *--bup->tail;
				if (dev->c_lflag & ECHO)
					tto_erase(dev, c);
				goto del;
			}
			return 0;
		}
		if (c == dev->c_cc[VKILL]) {
			tto_kill(dev, bup, c);
			bup->head = bup->tail = bup->buff;
			return 0;
		}
	}
	if (c && (c == dev->c_cc[VEOL] || c == '\n' || c == dev->c_cc[VEOF] || c == dev->c_cc[VEOL2])) {
		bup->tail = bup->head;
		eol = 1;
	}
	if (c && c == dev->c_cc[VEOF])
		goto done;
insert:
	if (bup->head > &bup->buff[bup->size - 1] || (bup->head == &bup->buff[bup->size - 1] && !eol)) {
		if (dev->c_iflag & IMAXBEL) {
			tto_putc(dev, '\a');
			kick(dev);
		}
		return 0;
	}
	if (dev->c_lflag & ECHO) {
		if (eol && c == '\n')
			tto_putc(dev, c);
		else
			tto_echo(dev, c);
	} else if (eol && c == '\n' && (dev->c_lflag & ECHONL)) {
		tto_putc(dev, c);
		kick(dev);
	}
	if (bup->tail < bup->head && (dev->flags & EDIT_INSERT)) {
		for (n = bup->head - bup->tail, p = bup->head; n--; p--)
			*p = p[-1];
		++bup->head;
		*bup->tail++ = c;
		w = 1;
	} else {
		p = bup->tail++;
		w = 0;
		if ((dev->c_lflag & ECHOCTL) && (c < ' ' || c == 0x7f))
			w = 1;
		x = 0;
		if ((dev->c_lflag & ECHOCTL) && (*p < ' ' || *p == 0x7f))
			x = 1;
		w -= x;
		*p = c;
		if (p == bup->head) {
			bup->head = p + 1;
			w = 0;
		}
	}
	if (dev->c_lflag & ECHO) {
		if (w) {
			c = 0;
			for (n = bup->head - bup->tail, p = bup->tail; n--; )
				c += tto_echo(dev, *p++);
			if (w < 0)
				c += tto_echo(dev, ' ');
			while (c--)
				tto_putc(dev, '\b');
		}
		kick(dev);
	}
done:
	if (eol) {
		atomic_set(&dev->flags, 0x10000);
		bup->tail = bup->buff;
		bup->cnt = bup->head - bup->buff;
		return 1;
	}
	return 0;
}

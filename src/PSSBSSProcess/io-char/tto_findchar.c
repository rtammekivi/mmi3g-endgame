/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

int tto_findchar(TTYBUF *bup, unsigned char c)
{
	unsigned char *p = bup->tail;
	int i;

	for (i = 0; i < bup->cnt; i++) {
		if (*p == c)
			return i + 1;
		if (++p >= bup->buff + bup->size)
			p = bup->buff;
	}
	return 0;
}

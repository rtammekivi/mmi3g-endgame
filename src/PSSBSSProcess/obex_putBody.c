/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

unsigned short obex_putBody(struct obex *o, unsigned char *p, int n) __asm__("FUN_081e3d0c");

unsigned short obex_putBody(struct obex *o, unsigned char *p, int n)
{
    unsigned short len = n - 3;
    int more = 1;

    if (o->f8->f12(o->f298, p + 3, &len, &more) != 32)
        o->f2ac = 0x81;
    len += 3;
    if (more == 0)
        o->f29c = 0;
    *p++ = 0x48;
    *p++ = len >> 8;
    *p = len;
    return len;
}

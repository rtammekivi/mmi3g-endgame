/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");

unsigned short obex_serverBody(struct obex *o, unsigned char *p, int n) __asm__("FUN_081e5278");

unsigned short obex_serverBody(struct obex *o, unsigned char *p, int n)
{
    unsigned short len = n - 3;
    int more = 1;
    int r;

    r = o->f8->f12(o->f220, p + 3, &len, &more);
    if (r != 32) {
        o->f235 = (unsigned char)r | 0x80;
        obex_serverReset(o);
    }
    len += 3;
    if (more == 0)
        o->f224 = 0;
    *p++ = 0x48;
    *p++ = len >> 8;
    *p = len;
    return len;
}

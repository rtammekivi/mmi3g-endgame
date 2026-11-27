/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_putByte(struct obex *o, unsigned char id, unsigned char val) __asm__("FUN_081e3e04");

int obex_putByte(struct obex *o, unsigned char id, unsigned char val)
{
    obex_lock();
    if (o == 0 || obex_fits(o, 2) == 0 || (id & 0xc0) != 0x80) {
        obex_unlock();
        return 0;
    }
    o->buf[o->f124++] = id;
    o->buf[o->f124++] = val;
    obex_unlock();
    return 1;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void bt_putBE32(unsigned char *p, unsigned v) __asm__("FUN_081ea0ec");

int obex_putU32(struct obex *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");

int obex_putU32(struct obex *o, unsigned char id, unsigned val)
{
    obex_lock();
    if (o == 0 || obex_fits(o, 5) == 0 || (id & 0xc0) != 0xc0) {
        obex_unlock();
        return 0;
    }
    o->buf[o->f124++] = id;
    bt_putBE32(o->buf + o->f124, val);
    o->f124 += 4;
    obex_unlock();
    return 1;
}

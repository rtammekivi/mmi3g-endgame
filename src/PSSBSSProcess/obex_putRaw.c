/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

int obex_putRaw(struct obex *o, unsigned char id, const void *data, unsigned short len) __asm__("FUN_081e3f14");

int obex_putRaw(struct obex *o, unsigned char id, const void *data, unsigned short len)
{
    obex_lock();
    if (o == 0 || obex_fits(o, len + 3) == 0 || ((id & 0xc0) != 0x40 && (id & 0xc0) != 0)) {
        obex_unlock();
        return 0;
    }
    if (id == 0x49)
        o->f0c = 1;
    o->buf[o->f124++] = id;
    o->buf[o->f124++] = (len + 3) >> 8;
    o->buf[o->f124++] = len + 3;
    if (len) {
        bt_memcpy(o->buf + o->f124, data, len);
        o->f124 += len;
    }
    obex_unlock();
    return 1;
}

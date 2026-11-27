/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_putRaw(struct obex *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3f14");

int obex_put(struct obex *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3fe8");

int obex_put(struct obex *o, unsigned char id, void *data, unsigned short len)
{
    if (o == 0 || (len & 1))
        return 0;
    return obex_putRaw(o, id, data, len);
}

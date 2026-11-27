/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

extern unsigned char obex_status __asm__("d_083d542c");

void obex_finish(struct obex *o, unsigned char status) __asm__("FUN_081e36f0");

void obex_finish(struct obex *o, unsigned char status)
{
    int z = 0;

    o->f2ad = z;
    o->f298 = z;
    o->f2a0 = z;
    o->f2a4 = z;
    o->ch.f22 = 2;
    obex_status = status;
    o->f2a8(&obex_status);
}

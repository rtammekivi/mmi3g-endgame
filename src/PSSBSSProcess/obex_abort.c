/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void obex_chSetPending(struct obex_ch *c) __asm__("FUN_081e4a88");
int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a64");

int obex_abort(struct obex *o) __asm__("FUN_081e3534");

int obex_abort(struct obex *o)
{
    int ret = 18;

    obex_lock();
    if (o != 0 && obex_valid(o)) {
        if (o->f2a4 != 2 && o->f2a4 != 3)
            ret = 1;
        else {
            ret = 0;
            if (o->f2ac == 0x81)
                ret = 11;
            else {
                o->f2ac = 0x82;
                if (o->ch.f20 != 0)
                    obex_chSetPending(&o->ch);
                else
                    obex_chSendFinal(o, 0xff, 0);
                o->f2ae++;
            }
        }
    }
    obex_unlock();
    return ret;
}

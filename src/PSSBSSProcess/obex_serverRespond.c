/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");
int obex_lowerReady(struct obex_lower *l) __asm__("FUN_081e5ed0");
void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");
extern unsigned char obex_btState __asm__("d_083d5444");

int obex_serverRespond(struct obex *o, unsigned char op) __asm__("FUN_081e4d70");

int obex_serverRespond(struct obex *o, unsigned char op)
{
    int ret;

    obex_lock();
    if (o == 0 || obex_serverValid(o) == 0)
        ret = 18;
    else if (obex_lowerReady(o->ch.lower)) {
        if ((op & 0x7f) > 32) {
            if (o->f22c != 0 || obex_btState == 15 || obex_btState == 14 || obex_btState == 13) {
                obex_serverReset(o);
                o->f235 = op | 0x80;
                o->f23c = 1;
                ret = 0;
            } else
                ret = 1;
        } else
            ret = 1;
    } else
        ret = 4;
    obex_unlock();
    return ret;
}

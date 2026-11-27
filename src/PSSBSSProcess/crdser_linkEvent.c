/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

void crdser_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_08212148");

void crdser_linkEvent(struct obex_link *l, unsigned char ev, int arg)
{
    struct crdser *s = (struct crdser *)((char *)l - 16);
    struct btport_uev uev;
    unsigned char v;

    switch (ev) {
    case 5:
        if (arg != 0)
            uev.code = 11;
        else
            uev.code = 10;
        break;
    case 6:
        uev.code = 12;
        s->cb(&uev, s->ctx);
        return;
    case 9:
        if (l->f10 == 0)
            uev.code = 14;
        else
            uev.code = 13;
        uev.a = 1;
        break;
    case 10:
        v = l->f10;
        if (v == 0) {
            uev.code = 14;
            uev.a = v;
        } else {
            uev.code = 13;
            uev.a = 0;
        }
        break;
    default:
        return;
    }
    s->cb(&uev, s->ctx);
}

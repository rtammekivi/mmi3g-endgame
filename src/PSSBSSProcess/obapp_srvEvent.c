/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "obapp.h"

void obapp_srvEvent(struct obapp_ent1 *e, unsigned char ev) __asm__("FUN_08223efc");

void obapp_srvEvent(struct obapp_ent1 *e, unsigned char ev)
{
    unsigned char i;
    struct obapp_h *h;

    e->state = ev;
    for (i = 0; i < 7; i++) {
        h = e->h[i];
        if (h != 0) {
            e->owner = h;
            h->cb(&e->state);
        }
    }
}

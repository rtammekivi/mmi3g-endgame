/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_serverRespond(struct obapp_ent1 *o, unsigned char op) __asm__("FUN_081e4d70");

int obapp_respond(struct obapp_h *h, unsigned char op) __asm__("FUN_08223570");

int obapp_respond(struct obapp_h *h, unsigned char op)
{
    int ret = 18;
    struct obapp_ent1 *e;

    obex_lock();
    if (h != 0) {
        e = &obapp_pool1.e[h->slot];
        if (h->idx > 6 || h->slot != 0 || e->h[h->idx] != h)
            ret = 18;
        else if ((h != 0 && h != e->owner) || e->active == 0)
            ret = 1;
        else
            ret = obex_serverRespond(e, op);
    }
    obex_unlock();
    return ret;
}

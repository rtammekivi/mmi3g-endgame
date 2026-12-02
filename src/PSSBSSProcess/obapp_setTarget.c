/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_putU32(struct obapp_ent1 *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
void obex_serverSetTarget(struct obapp_ent1 *o, void *x) __asm__("FUN_081e4e14");

int obapp_setTarget(struct obapp_h *h, void *t) __asm__("FUN_08223610");

int obapp_setTarget(struct obapp_h *h, void *t)
{
    int ret = 18;
    struct obapp_ent1 *e;

    obex_lock();
    if (h != 0) {
        e = &obapp_pool1.e[h->slot];
        if (t == 0 || h->idx > 6 || h->slot != 0 || e->h[h->idx] != h)
            ret = 18;
        else if (e->owner != h || e->state != 7)
            ret = 1;
        else {
            if (e->active == 5 && e->conn != 0 && e->conn != -1)
                obex_putU32(e, 0xc3, e->conn);
            e->target = t;
            obex_serverSetTarget(e, t);
            ret = 0;
        }
    }
    obex_unlock();
    return ret;
}

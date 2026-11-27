/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_lowerCtl(struct obapp_ent1 *o, void *arg) __asm__("FUN_081e5d4c");

int obapp_ctl(struct obapp_h *h, void *arg) __asm__("FUN_082236dc");

int obapp_ctl(struct obapp_h *h, void *arg)
{
    struct obapp_ent1 *e;

    obex_lock();
    if (h == 0 || arg == 0) {
        obex_unlock();
        return 0;
    }
    e = &obapp_pool1.e[h->slot];
    obex_unlock();
    return obex_lowerCtl(e, arg);
}

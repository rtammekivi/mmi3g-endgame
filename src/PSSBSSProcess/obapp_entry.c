/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");

struct obapp_ent1 *obapp_entry(struct obapp_h *h) __asm__("FUN_0822341c");

struct obapp_ent1 *obapp_entry(struct obapp_h *h)
{
    obex_lock();
    if (h == 0 || h->slot != 0) {
        obex_unlock();
        return 0;
    }
    obex_unlock();
    return &obapp_pool1.e[h->slot];
}

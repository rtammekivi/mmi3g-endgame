/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_serverRemoveReq(struct obapp_ent1 *o, void *r) __asm__("FUN_081e4f6c");
int obex_serverPut(struct obapp_ent1 *o) __asm__("FUN_081e4ce0");

int obapp_unregister(struct obapp_h *h) __asm__("FUN_0822346c");

int obapp_unregister(struct obapp_h *h)
{
    int ret = 18;
    struct obapp_ent1 *e;
    unsigned char i;

    obex_lock();
    if (h != 0) {
        ret = 0;
        if (obapp_pool1.init == 1) {
            e = &obapp_pool1.e[h->slot];
            if (h->idx > 6 || h->slot != 0 || h->nitem > 1 || e->h[h->idx] != h)
                ret = 18;
            else {
                ret = 1;
                if (obapp_pool1.n != 0) {
                    if (e->active != 0) {
                        ret = 11;
                        if (e->owner == h)
                            goto out;
                    }
                    {
                        unsigned char x = h->idx;
                        register int k __asm__("r1") = 0x678;

                        *(struct obapp_h **)((char *)e + k + x * 4) = 0;
                    }
                    for (i = 0; i < h->nitem; i++)
                        obex_serverRemoveReq(e, h->item[i]);
                    ret = 0;
                    if (--e->used == 0) {
                        obapp_pool1.n--;
                        ret = obex_serverPut(e);
                    }
                }
            }
        }
    }
out:
    __asm__ volatile ("" : : "r" (ret));
    obex_unlock();
    __asm__ volatile ("" : : "r" (ret));
    return ret;
}

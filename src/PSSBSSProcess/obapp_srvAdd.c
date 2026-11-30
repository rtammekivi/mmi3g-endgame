/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
unsigned char obapp_slotFree(unsigned char *slot, unsigned char kind) __asm__("FUN_08223190");
unsigned char obex_defaultMode(void) __asm__("FUN_081e5c68");
int obex_serverStart(void *o, void *cb, unsigned char mode) __asm__("FUN_081e4bf0");
void obapp_srvChEvent(void *o, int ev) __asm__("FUN_0822523c");
int obex_serverAddReq(void *o, void *r) __asm__("FUN_081e4e8c");
int obex_serverPut(void *o) __asm__("FUN_081e4ce0");

int obapp_srvAdd(struct obapp_h *h, void *ops) __asm__("FUN_08223208");

int obapp_srvAdd(struct obapp_h *h, void *ops)
{
    int ret = 0;
    unsigned char slot;
    unsigned char i;
    struct obapp_ent1 *e;

    obex_lock();
    if (obapp_pool1.init != 1)
        ret = 1;
    else if (h == 0 || ops == 0 || h->idx > 6 || h->slot != 0 || h->event == 0 || h->nitem > 1
             || (unsigned char)(h->f14 - 1) > 1 || (h->f14 == 1 && obapp_pool1.e[0].h[h->idx] != 0))
        ret = 18;
    else {
        if (obapp_pool1.n == 0 && h->f14 == 2) {
            ret = 12;
            if (obapp_slotFree(&slot, 1) == 0)
                goto out;
            bt_memset(&obapp_pool1.e[slot], 0, 0x158);
            e = &obapp_pool1.e[slot];
            e->buf = obapp_pool1.e[slot].f628 + 1;
            e->bufsz = 63;
            e->ops = ops;
            ret = obex_serverStart(e, obapp_srvChEvent, obex_defaultMode());
            if (ret != 0)
                goto out;
            h->slot = slot;
            obapp_pool1.n++;
        } else if (obapp_pool1.n != 0 && h->f14 == 2) {
            ret = 12;
            goto out;
        }
        if (ret == 0) {
            for (i = 0; i < h->nitem; i++) {
                ret = obex_serverAddReq(&obapp_pool1.e[h->slot], h->item[i]);
                if (ret != 0) {
                    if (obapp_pool1.e[h->slot].used == 0)
                        obex_serverPut(&obapp_pool1.e[h->slot]);
                    goto out;
                }
            }
            obapp_pool1.e[h->slot].used++;
            obapp_pool1.e[h->slot].h[h->idx] = h;
            if (h->cb == 0)
                h->cb = h->event;
        }
    }
out:
    obex_unlock();
    return ret;
}

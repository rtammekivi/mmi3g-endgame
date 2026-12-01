/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
unsigned char obapp_slotFree(unsigned char *slot, unsigned char kind) __asm__("FUN_08223190");
unsigned char obex_defaultMode(void) __asm__("FUN_081e5c68");
int obex_start(void *o, void *cb, unsigned char mode) __asm__("FUN_081e3178");
void obex_srvChEvent(void *o, int ev) __asm__("FUN_0822432c");

int obex_srvCreate(struct obsrv *p, struct obsrv_ops *ops) __asm__("FUN_0822374c");

int obex_srvCreate(struct obsrv *p, struct obsrv_ops *ops)
{
    int ret = 0;
    unsigned char slot;
    struct obapp_ent2 *e;

    obex_lock();
    if (obapp_pool2.init != 1)
        ret = 1;
    else if (p == 0 || ops == 0 || p->type > 6 || p->f0d != 0 || p->event == 0 || (unsigned char)(p->f0c - 1) > 1
             || (p->f0c == 1 && obapp_pool2.e[0].h[p->type] != 0))
        ret = 18;
    else {
        if (obapp_pool2.n == 0 && p->f0c == 2) {
            ret = 12;
            if (obapp_slotFree(&slot, 2) == 0)
                goto out;
            bt_memset(&obapp_pool2.e[slot], 0, 0x158);
            e = &obapp_pool2.e[slot];
            e->buf = obapp_pool2.e[slot].f528;
            e->bufsz = 0x115;
            e->ops = ops;
            ret = obex_start(e, obex_srvChEvent, obex_defaultMode());
            if (ret != 0)
                goto out;
            p->f0d = slot;
            obapp_pool2.n++;
        } else if (obapp_pool2.n != 0 && p->f0c == 2) {
            ret = 12;
            goto out;
        }
        if (ret == 0) {
            obapp_pool2.e[p->f0d].used++;
            obapp_pool2.e[p->f0d].h[p->type] = p;
            p->hs.f24 = 0;
            p->hs.cid = -1;
            if (p->f8 == 0)
                p->f8 = (int)p->event;
        }
    }
out:
    obex_unlock();
    return ret;
}

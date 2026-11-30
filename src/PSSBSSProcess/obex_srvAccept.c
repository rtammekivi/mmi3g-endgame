/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int obex_put(void *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3fe8");
int obex_putStr(void *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3f14");
int obex_putByte(void *o, unsigned char id, unsigned char val) __asm__("FUN_081e3e04");
unsigned int bt_getBE32(unsigned char *p) __asm__("FUN_081ea03e");
int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
void obex_resetF124(void *o) __asm__("FUN_081e3d90");
void obex_serverFinish(void *o) __asm__("FUN_081e5008");

int obex_srvAccept(struct obapp_h *p) __asm__("FUN_0822482c");

static int obex_putHdrs(struct obapp_ent1 *e)
{
    int ret;
    struct obapp_hdr *h;
    unsigned char i;
    unsigned int v;

    ret = 1;
    for (i = 0; i < 3; i++) {
        h = &e->hdr[i];
        if (h->id == 0)
            continue;
        switch (h->id & 0xc0) {
        case 0x00:
            if (e->hdr[i].len > 2)
                ret = obex_put(e, h->id, e->hdr[i].data, e->hdr[i].len);
            else
                ret = obex_put(e, h->id, 0, 0);
            break;
        case 0x40:
            ret = obex_putStr(e, h->id, e->hdr[i].data, e->hdr[i].len);
            break;
        case 0x80:
            ret = obex_putByte(e, h->id, *(unsigned char *)e->hdr[i].data);
            break;
        case 0xc0:
            v = bt_getBE32(e->hdr[i].data);
            ret = obex_putU32(e, h->id, v);
            break;
        }
        if (ret == 0) {
            bt_memset(&e->hdr[i], 0, 12);
            return 0;
        }
    }
    if (ret == 1)
        for (i = 0; i < 3; i++)
            bt_memset(&e->hdr[i], 0, 12);
    return ret;
}

int obex_srvAccept(struct obapp_h *p)
{
    int ret = 18;
    struct obapp_ent1 *e;

    obex_lock();
    if (p == 0)
        goto out;
    e = &obapp_pool1.e[p->slot];
    if (p->idx > 6 || p->slot != 0 || e->h[p->idx] != p) {
        ret = 18;
        goto out;
    }
    __asm__ ("" : : "r" (p));
    if (e->owner != p || e->pending == 0
        || (e->state != 2 && (unsigned short)*(unsigned int *)&e->state != 0x701)) {
        ret = 1;
        goto out;
    }
    ret = obex_putHdrs(e);
    if (ret == 0) {
        obex_resetF124(e);
        ret = 1;
    } else {
        e->pending = 0;
        obex_serverFinish(e);
        ret = 0;
    }
out:
    obex_unlock();
    return ret;
}

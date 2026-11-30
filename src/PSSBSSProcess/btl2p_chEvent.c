/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"
#include "obexlink.h"

struct btl2p_chEv {
    unsigned char code;
    char pad1;
    unsigned short status;
    char pad4[8];
    unsigned short len;
    char pade[2];
    void *data;
};

char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
int obex_linkAdd(struct obex_link *l, void (*cb)(void)) __asm__("FUN_081e7adc");
void btl2p_nop(void) __asm__("FUN_0820ce9c");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms) __asm__("FUN_081e8094");
int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int bt_linkFree(void *l) __asm__("FUN_081e7bb8");
int bt_regRemove2(struct dl *r) __asm__("FUN_081f0aac");
int btl2p_release(struct btl2p *p) __asm__("FUN_0820d128");

static struct btl2p_slot *btl2p_slotByCid(unsigned short cid)
{
    struct btl2p_slot *s;

    if (cid == 0)
        return 0;
    for (s = btl2p_slots; s < &btl2p_slots[2]; s++)
        if (s->p != 0 && s->p->cid == cid)
            return s;
    return 0;
}

void btl2p_chEvent(unsigned short cid, struct btl2p_chEv *ev) __asm__("FUN_0820d454");

void btl2p_chEvent(unsigned short cid, struct btl2p_chEv *ev)
{
    struct btl2p_slot *s;
    struct btl2p *p;
    struct btl2p_uev uev;
    struct obex_link *l;
    char *info;
    unsigned char *lk;

    if (ev == 0)
        return;
    s = btl2p_slotByCid(cid);
    if (s == 0)
        return;
    p = s->p;
    if (p == 0)
        return;
    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 2:
        if (ev->status == 0) {
            lk = (unsigned char *)p->link + 60;
            l = (struct obex_link *)p->pad18;
            info = btmgr_getLocalInfo();
            if (obex_linkAdd(l, btl2p_nop) != 18) {
                if (obex_linkOpen(l, lk) != 0)
                    bt_linkFree(l);
                else if (obex_linkSetTimeout(l, info, *(unsigned int *)(info + 8)) != 0
                         || obex_linkSetF5d(l, info[12]) != 0) {
                    obex_linkClose(l);
                    bt_linkFree(l);
                }
            }
        }
        p->state = 3;
        uev.code = 0;
        ((btl2p_cb)p->cb)(&uev, p->ctx);
        break;
    case 5:
        uev.code = 5;
        uev.a = ev->data;
        uev.b = (void *)(unsigned int)ev->len;
        if (((btl2p_cb)p->cb)(&uev, p->ctx) == 0) {
            StarRec_PAL_memset(&uev, 0, sizeof(uev));
            uev.code = 6;
            ((btl2p_cb)p->cb)(&uev, p->ctx);
        }
        break;
    case 4:
        l = (struct obex_link *)p->pad18;
        obex_linkClose(l);
        bt_linkFree(l);
        if (p->state == 1)
            uev.code = 1;
        else
            uev.code = 2;
        ((btl2p_cb)p->cb)(&uev, p->ctx);
        p->cid = 0;
        bt_regRemove2(&p->reg);
        p->state = 2;
        btl2p_release(p);
        break;
    case 6:
        uev.code = 3;
        ((btl2p_cb)p->cb)(&uev, p->ctx);
        break;
    case 3:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    default:
        return;
    }
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

struct btport_lnk {
    char pad0[0x3c];
    unsigned int lap;
    unsigned short nap;
};

struct btport_chEv {
    unsigned char code;
    char pad1[7];
    unsigned short len;
    char padA[2];
    union {
        struct btport_lnk *lnk;
        void *data;
    } u;
};

struct btport_cev {
    int code;
    union {
        void *p;
        int n;
    } a;
    union {
        void *p;
        int n;
    } b;
};

int bt_addrFormat(unsigned lap, unsigned short nap, char *buf) __asm__("FUN_0820230c");
int bt_chMuxFlag(struct bt_ch *c) __asm__("FUN_081f42b0");
int bt_chFlowSet(struct bt_ch *c, void *arg, int later) __asm__("FUN_081f40ac");

void btport_chEvent(struct bt_ch *ch, struct btport_chEv *e) __asm__("FUN_0820bc48");

void btport_chEvent(struct bt_ch *ch, struct btport_chEv *e)
{
    struct btport *p = ch->owner;
    struct btport_cev uev;
    char buf[18];

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (e->code) {
    case 1:
        p->link = (int)e->u.lnk;
        uev.code = 1;
        if (bt_addrFormat(e->u.lnk->lap, e->u.lnk->nap, buf) != 0)
            buf[0] = 0;
        uev.a.p = buf;
        p->cb(&uev, p->ctx);
        break;
    case 2:
        bt_chMuxFlag(ch);
        p->state = 5;
        uev.code = 2;
        if (bt_addrFormat(e->u.lnk->lap, e->u.lnk->nap, buf) != 0)
            buf[0] = 0;
        uev.b.p = buf;
        p->cb(&uev, p->ctx);
        break;
    case 3:
        uev.code = 4;
        p->cb(&uev, p->ctx);
        break;
    case 5:
        uev.code = 8;
        uev.a.p = e->u.data;
        uev.b.n = e->len;
        switch (p->cb(&uev, p->ctx)) {
        case 0:
            StarRec_PAL_memset(&uev, 0, sizeof(uev));
            uev.code = 9;
            p->cb(&uev, p->ctx);
            break;
        case 1:
            bt_chFlow(ch, 1);
            return;
        default:
            return;
        }
        break;
    case 4:
        if (p->opened != 0) {
            uev.code = 5;
            p->cb(&uev, p->ctx);
            p->state = 1;
        } else {
            if (p->state == 3)
                uev.code = 3;
            else
                uev.code = 5;
            p->cb(&uev, p->ctx);
            p->state = 4;
            btport_release(p);
        }
        return;
    case 6:
        uev.code = 6;
        p->cb(&uev, p->ctx);
        break;
    case 7:
        return;
    case 8:
        bt_chFlowSet(ch, e->u.data, 0);
        return;
    default:
        return;
    }
}

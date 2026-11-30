/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

struct btl2p_svc {
    unsigned char f0[8];
    char *owner;
    unsigned char fc;
    unsigned char fd[3];
    const unsigned char *uuid;
    unsigned short n;
    unsigned char f16[2];
    void (*cb)(struct btl2p_ev *ev);
    unsigned char f1c[0x2a - 0x1c];
    unsigned short state;
    unsigned short attr;
    unsigned char f2e;
    unsigned char f2f;
    int type;
    unsigned short len;
    unsigned char f36[2];
    unsigned char *val;
};

struct btl2p_sev {
    unsigned char code;
    unsigned char reason;
    struct btl2p *p;
    union {
        int link;
        struct btl2p_svc *svc;
    } u;
    unsigned char status;
};

struct btl2p_psm {
    void (*cb)(unsigned short cid, void *ev);
    unsigned short psm;
    unsigned short mtu;
    unsigned short f8;
};

extern struct btl2p_svc btl2p_svc __asm__("d_083c16f8");
extern const unsigned char btl2p_uuids[] __asm__("d_083901a4");

struct btl2p *btl2p_find(char *h) __asm__("FUN_0820ced4");
int btl2p_svcSearch(struct btl2p_svc *s, unsigned char a) __asm__("FUN_081f86f8");
int sdp_parse(struct btl2p_svc *s) __asm__("FUN_081f7f48");
void btl2p_secEvent(void *ev) __asm__("FUN_08228778");
int bt_secRegister(struct dl *s) __asm__("FUN_081f0a08");
void btl2p_chEvent(unsigned short cid, void *ev) __asm__("FUN_0820d454");
int bt_l2PsmRegister(struct btl2p_psm *p) __asm__("FUN_08227918");
int bt_l2Connect(struct btl2p_psm *p, unsigned short psm, int link, int a, unsigned short *cid) __asm__("FUN_08227bec");
int btl2p_release(struct btl2p *p) __asm__("FUN_0820d128");

void btl2p_event(struct btl2p_ev *e)
{
    struct btl2p_sev *ev = (struct btl2p_sev *)e;
    struct btl2p *p = ev->p;
    struct btl2p_uev uev;
    int ret;
    int r;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 6:
        if (ev->status == 0)
            p->state = 0;
        return;
    case 7:
        if (ev->reason == 0) {
            p->state = 1;
            btl2p_svc.owner = (char *)p->link;
            btl2p_svc.fc = 6;
            btl2p_svc.uuid = btl2p_uuids;
            btl2p_svc.n = 26;
            btl2p_svc.cb = btl2p_event;
            if (btl2p_svcSearch(&btl2p_svc, 0) != 2)
                ret = 5;
            else
                ret = 0;
            if (ret == 0)
                return;
            uev.code = 1;
            ((btl2p_cb)p->cb)(&uev, p->ctx);
            p->state = 2;
        } else {
            uev.code = 1;
            ((btl2p_cb)p->cb)(&uev, p->ctx);
            return;
        }
        break;
    case 50:
        p = btl2p_find(ev->u.svc->owner + 76);
        ev->u.svc->state = 4;
        ev->u.svc->attr = 0x100;
        ev->u.svc->f2e = 0;
        if (sdp_parse(ev->u.svc) != 0) {
            uev.code = 1;
            ((btl2p_cb)p->cb)(&uev, p->ctx);
            p->state = 2;
            break;
        }
        if (ev->u.svc->type == 2 && ev->u.svc->len == 2) {
            r = (ev->u.svc->val[0] << 8) + ev->u.svc->val[1];
            p->fa8 = r;
        } else if (ev->u.svc->type == 4 && ev->u.svc->len == 4) {
            r = (ev->u.svc->val[0] << 24) + (ev->u.svc->val[1] << 16) + (ev->u.svc->val[2] << 8)
                + ev->u.svc->val[3];
            p->fa8 = r;
        } else
            return;
        p->seccb = btl2p_secEvent;
        p->secpsm = p->fa8;
        p->secflags = 3;
        bt_secRegister(&p->reg);
        ((struct btl2p_psm *)p->slot)->cb = btl2p_chEvent;
        ((struct btl2p_psm *)p->slot)->psm = 0;
        ((struct btl2p_psm *)p->slot)->mtu = 672;
        ((struct btl2p_psm *)p->slot)->f8 = 672;
        r = bt_l2PsmRegister((struct btl2p_psm *)p->slot);
        switch (r) {
        case 0:
        case 5:
        case 11:
            r = bt_l2Connect((struct btl2p_psm *)p->slot, p->fa8, p->link, 0, &p->cid);
            break;
        }
        if (r == 2)
            return;
        uev.code = 1;
        ((btl2p_cb)p->cb)(&uev, p->ctx);
        p->state = 2;
        break;
    case 51:
        p = btl2p_find(ev->u.svc->owner + 76);
        uev.code = 1;
        ((btl2p_cb)p->cb)(&uev, p->ctx);
        p->state = 2;
        break;
    case 52:
        p = btl2p_find(ev->u.svc->owner + 76);
        uev.code = 1;
        ((btl2p_cb)p->cb)(&uev, p->ctx);
        p->state = 2;
        break;
    default:
        return;
    }
    btl2p_release(p);
}

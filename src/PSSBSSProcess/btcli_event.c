/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

struct btcli_svc {
    unsigned char f0[8];
    char *owner;
    unsigned char fc;
    unsigned char fd[3];
    const unsigned char *uuid;
    unsigned short n;
    unsigned char f16[2];
    void (*cb)(struct btcli_ev *ev);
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

struct btcli_sev {
    unsigned char code;
    unsigned char reason;
    struct btcli *c;
    union {
        int link;
        struct btcli_svc *svc;
    } u;
    unsigned char status;
};

struct btcli_chEv;

extern struct btcli_svc btcli_svc __asm__("d_083c1680");
extern const unsigned char btcli_uuids[] __asm__("d_08390188");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
struct btcli *btcli_find(char *h) __asm__("FUN_0820c7d8");
int btcli_svcSearch(struct btcli_svc *s, unsigned char a) __asm__("FUN_081f86f8");
int sdp_parse(struct btcli_svc *s) __asm__("FUN_081f7f48");
int bt_chAccept(int link, unsigned char srv, struct bt_ch *c, unsigned char n) __asm__("FUN_081f3ca8");
void btcli_chEvent(struct bt_ch *ch, struct btcli_chEv *ev) __asm__("FUN_0820cce4");
int btcli_release(struct btcli *c) __asm__("FUN_0820c9f0");

void btcli_event(struct btcli_ev *e)
{
    struct btcli_sev *ev = (struct btcli_sev *)e;
    struct btcli *c = ev->c;
    struct btcli_uev uev;
    int ret;
    int r;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 6:
        if (ev->status == 0) {
            c->state = 0;
            if (c->cb == 0)
                internStarRec_PAL_free(c);
        }
        return;
    case 7:
        if (ev->reason == 0) {
            c->state = 2;
            btcli_svc.owner = (char *)c->link;
            btcli_svc.fc = 6;
            btcli_svc.uuid = btcli_uuids;
            btcli_svc.n = 26;
            btcli_svc.cb = btcli_event;
            ret = 0;
            if (btcli_svcSearch(&btcli_svc, 0) != 2)
                ret = 5;
            if (ret == 0)
                return;
            uev.code = 1;
            btcli_notify(c, &uev, c->ctx);
            c->state = 3;
        } else {
            uev.code = 1;
            btcli_notify(c, &uev, c->ctx);
            return;
        }
        break;
    case 50:
        c = btcli_find(ev->u.svc->owner + 76);
        ev->u.svc->state = 4;
        ev->u.svc->attr = 3;
        ev->u.svc->f2e = 0;
        r = sdp_parse(ev->u.svc);
        if (r != 0) {
            uev.code = 1;
            btcli_notify(c, &uev, c->ctx);
            c->state = 3;
            break;
        }
        if (ev->u.svc->type != 1 || ev->u.svc->len != 1)
            return;
        c->srv = *ev->u.svc->val;
        c->ch.f8 = (void *)btcli_chEvent;
        c->ch.mtu = 300;
        c->ch.f0e = r;
        c->ch.owner = c;
        if (bt_chAccept(c->link, c->srv, &c->ch, 1) == 2)
            return;
        uev.code = 1;
        btcli_notify(c, &uev, c->ctx);
        c->state = 3;
        break;
    case 51:
        c = btcli_find(ev->u.svc->owner + 76);
        uev.code = 1;
        btcli_notify(c, &uev, c->ctx);
        c->state = 3;
        break;
    case 52:
        c = btcli_find(ev->u.svc->owner + 76);
        uev.code = 1;
        btcli_notify(c, &uev, c->ctx);
        c->state = 3;
        break;
    default:
        return;
    }
    btcli_release(c);
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

struct btpc_svc {
    unsigned char f0[8];
    char *owner;
    unsigned char fc;
    unsigned char fd[3];
    const unsigned char *uuid;
    unsigned short n;
    unsigned char f16[2];
    void (*cb)(struct btport_ev *ev);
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

struct btpc_ev {
    unsigned char code;
    unsigned char reason;
    struct btpc *s;
    union {
        int link;
        struct btpc_svc *svc;
    } u;
    unsigned char status;
};

extern struct btpc_svc btpc_svc __asm__("d_083c17bc");
extern const unsigned char btpc_uuids[] __asm__("d_083901c0");

struct btpc *btpc_find(char *h) __asm__("FUN_0820d88c");
int btpc_svcSearch(struct btpc_svc *s, unsigned char a) __asm__("FUN_081f86f8");
int sdp_parse(struct btpc_svc *s) __asm__("FUN_081f7f48");
int btport_connect(struct btport *p, void *addr, unsigned char srv) __asm__("FUN_0820bbbc");
void btpc_release(struct btpc *p) __asm__("FUN_0820dc24");

void btpc_event(struct btport_ev *e)
{
    struct btpc_ev *ev = (struct btpc_ev *)e;
    struct btpc *s = ev->s;
    struct btport_uev uev;
    int r;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 7:
        if (ev->reason == 0) {
            s->state = 4;
            btpc_svc.owner = (char *)s->fa8;
            btpc_svc.fc = 6;
            btpc_svc.uuid = btpc_uuids;
            btpc_svc.n = 18;
            btpc_svc.cb = btpc_event;
            r = btpc_svcSearch(&btpc_svc, 0) == 2;
            if (r)
                return;
            uev.code = 3;
            s->cb(&uev, s->ctx);
            s->state = r;
        } else {
            uev.code = 3;
            s->cb(&uev, s->ctx);
            s->state = 0;
            return;
        }
        break;
    case 6:
        if (ev->status == 0)
            s->state = 0;
        return;
    case 50:
        s = btpc_find(ev->u.svc->owner + 76);
        ev->u.svc->state = 4;
        ev->u.svc->attr = 3;
        ev->u.svc->f2e = 0;
        r = sdp_parse(ev->u.svc);
        if (r != 0) {
            uev.code = 3;
            s->cb(&uev, s->ctx);
            s->state = 0;
        } else if (ev->u.svc->type == 1 && ev->u.svc->len == 1
                   && btport_connect(s->port, (char *)s->fa8 + 60, *ev->u.svc->val) != 0) {
            uev.code = 3;
            s->cb(&uev, s->ctx);
            s->state = r;
        }
        break;
    case 51:
        s = btpc_find(ev->u.svc->owner + 76);
        uev.code = 3;
        s->cb(&uev, s->ctx);
        s->state = 0;
        break;
    case 52:
        s = btpc_find(ev->u.svc->owner + 76);
        uev.code = 3;
        s->cb(&uev, s->ctx);
        s->state = 0;
        break;
    default:
        return;
    }
    btpc_release(s);
}

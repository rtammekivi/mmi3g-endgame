/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

struct btser_sdp {
    unsigned char f0[8];
    char *owner;
    unsigned char f0c[0x2a - 0x0c];
    unsigned state : 16;
    unsigned f2c : 16;
    unsigned f2e : 8;
    unsigned char f2f;
    int type;
    unsigned short len;
    unsigned char f36[2];
    unsigned char *val;
};

struct btser_sdpReq {
    unsigned char f0[8];
    struct obex_dev *dev;
    unsigned char fc;
    void *uuids;
    unsigned short n;
    void (*cb)(struct btport_ev *ev);
};

extern struct btser_sdpReq btser_sdpReq __asm__("d_083c15fc");
extern unsigned char btser_uuids[] __asm__("d_08390150");

struct btser *btser_find(char *head) __asm__("FUN_0820c1b4");
int btser_sdpSearch(struct btser_sdpReq *r, unsigned char a) __asm__("FUN_081f86f8");
int sdp_parse(struct btser_sdp *s) __asm__("FUN_081f7f48");
int btport_connect(struct btport *p, void *addr, unsigned char srv) __asm__("FUN_0820bbbc");
void btser_release(struct btser *s) __asm__("FUN_0820c370");

#define Q ((struct btser_sdp *)ev->link)

void btser_event(struct btport_ev *ev)
{
    struct btser *s = (struct btser *)ev->port;
    struct btport_uev uev;
    int r;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 7:
        if (ev->reason == 0) {
            btser_sdpReq.dev = s->dev;
            btser_sdpReq.fc = 6;
            btser_sdpReq.uuids = btser_uuids;
            btser_sdpReq.n = 26;
            btser_sdpReq.cb = btser_event;
            r = btser_sdpSearch(&btser_sdpReq, 0) == 2;
            if (r)
                return;
            uev.code = 3;
            s->cb(&uev, s->ctx);
            s->fa0 = r;
            break;
        }
        uev.code = 3;
        s->cb(&uev, s->ctx);
        s->fa0 = 0;
        return;
    case 6:
        if (ev->status == 0)
            s->fa0 = 0;
        return;
    case 50:
        s = btser_find(Q->owner + 76);
        Q->state = 4;
        Q->f2c = 3;
        Q->f2e = 0;
        r = sdp_parse(Q);
        if (r != 0) {
            uev.code = 3;
            s->cb(&uev, s->ctx);
            s->fa0 = 0;
            break;
        }
        if (Q->type == 1 && Q->len == 1 && btport_connect(s->port, (char *)s->dev + 60, *Q->val) != 0) {
            uev.code = 3;
            s->cb(&uev, s->ctx);
            s->fa0 = r;
        }
        break;
    case 51:
        s = btser_find(Q->owner + 76);
        uev.code = 3;
        s->cb(&uev, s->ctx);
        s->fa0 = 0;
        break;
    case 52:
        s = btser_find(Q->owner + 76);
        uev.code = 3;
        s->cb(&uev, s->ctx);
        s->fa0 = 0;
        break;
    default:
        return;
    }
    btser_release(s);
}

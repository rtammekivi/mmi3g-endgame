/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

struct crdser_sdp {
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

struct crdser_sdpReq {
    unsigned char f0[8];
    struct obex_dev *dev;
    unsigned char fc;
    void *uuids;
    unsigned short n;
    void (*cb)(struct btport_ev *ev);
};

extern struct crdser_sdpReq crdser_sdpReq __asm__("d_083d359c");
extern unsigned char crdser_uuids[] __asm__("d_08390478");

struct crdser *crdser_find(struct dl *head) __asm__("FUN_082121c0");
int crdser_sdpSearch(struct crdser_sdpReq *r, unsigned char a) __asm__("FUN_081f86f8");
int sdp_parse(struct crdser_sdp *s) __asm__("FUN_081f7f48");
int btport_connect(struct btport *p, void *addr, unsigned char srv) __asm__("FUN_0820bbbc");
void crdser_release(struct crdser *s) __asm__("FUN_082125f4");

#define Q ((struct crdser_sdp *)ev->link)

void crdser_event(struct btport_ev *ev)
{
    struct crdser *s = (struct crdser *)ev->port;
    struct btport_uev uev;
    int r;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 7:
        if (ev->reason == 0) {
            s->fa0 = 3;
            crdser_sdpReq.dev = s->dev;
            crdser_sdpReq.fc = 6;
            crdser_sdpReq.uuids = crdser_uuids;
            crdser_sdpReq.n = 12;
            crdser_sdpReq.cb = crdser_event;
            r = crdser_sdpSearch(&crdser_sdpReq, 0) == 2;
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
        s = crdser_find((struct dl *)(Q->owner + 76));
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
        s = crdser_find((struct dl *)(Q->owner + 76));
        uev.code = 3;
        s->cb(&uev, s->ctx);
        s->fa0 = 0;
        break;
    case 52:
        s = crdser_find((struct dl *)(Q->owner + 76));
        uev.code = 3;
        s->cb(&uev, s->ctx);
        s->fa0 = 0;
        break;
    default:
        return;
    }
    crdser_release(s);
}

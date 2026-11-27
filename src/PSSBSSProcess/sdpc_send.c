/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

extern struct {
    struct bt_l2reg reg;
    char pad8[4];
    unsigned short tid;
} sdpc __asm__("d_083e5dd8");

int bt_l2connect(struct bt_l2reg *reg, unsigned short psm, void *addr, int a4, unsigned short *cid) __asm__("FUN_08227bec");
unsigned short bt_linkMtu(unsigned short cid) __asm__("FUN_082279c0");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_l2Send(unsigned short cid, void *f) __asm__("FUN_08227e14");

int sdpc_send(struct bt_sdpSrv *s) __asm__("FUN_081f8574");

static inline int sdpc_sendReq(struct bt_sdpSrv *s)
{
    unsigned char *h;

    if (s->cur->f14 + 5 > bt_linkMtu(s->cid9c))
        return 12;
    h = (unsigned char *)s + 20;
    h[0xc8] = s->cur->type;
    bt_putBE16(h + 0xc9, sdpc.tid);
    bt_putBE16(h + 0xcb, s->cur->f14 + s->cur->f20);
    s->fr.f1f = 5;
    s->tid = sdpc.tid;
    sdpc.tid++;
    s->fr.data = s->cur->f10;
    s->fr.len = s->cur->f14;
    s->fr.f14 = s->cur->f1c;
    s->fr.f18 = s->cur->f20;
    s->fr.fe = 4;
    return bt_l2Send(s->cid9c, &s->fr);
}

int sdpc_send(struct bt_sdpSrv *s)
{
    int r;

    if (s->reqs.next == &s->reqs)
        return 0;
    s->cur = (struct bt_sdpReq *)dl_removeHead(&s->reqs);
    if (s->state != 3)
        return 17;
    switch (s->fe6) {
    case 1:
        return 2;
    case 0:
        r = bt_l2connect(&sdpc.reg, 1, s, 0, &s->cid9c);
        if (r != 2)
            return r;
        s->fe6 = 1;
        return 2;
    case 2:
        return sdpc_sendReq(s);
    }
    dl_insertHead(&s->reqs, &s->cur->link);
    s->cur = 0;
    return 2;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secEv {
    unsigned char code;
    unsigned char f1[7];
    struct bt_sec *sec;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");
void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
int bt_l2confRsp(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short result, unsigned short flags) __asm__("FUN_08228150");
void bt_l2secCb(struct bt_secEv *e) __asm__("FUN_08228778");
void bt_l2confRspSend(struct bt_l2ch *c) __asm__("FUN_082287b4");

void bt_l2secCb(struct bt_secEv *e)
{
    struct bt_l2ch *c = (struct bt_l2ch *)((char *)e->sec - 0x38);

    c->flags &= ~1;
    if (e->code == 0x28)
        bt_l2chEvent(c, 19);
    else if (e->code == 0x29)
        bt_l2chEvent(c, 20);
}

void bt_l2confRspSend(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;

    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x2000;
        bt_glob.sigFlags |= 2;
        return;
    }
    c->flags &= ~0x2000;
    bt_memcpy(p->data, c->opt, c->optLen);
    p->len = c->optLen;
    if (bt_l2confRsp(c, p, c->result, c->flags >> 7 & 1) != 2)
        dl_insertTail(&bt_glob.sigq, &p->dl);
}

void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
int bt_l2confReq(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short flags) __asm__("FUN_0822809c");
void bt_l2confReqSend(struct bt_l2ch *c) __asm__("FUN_08228864");

void bt_l2confReqSend(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;

    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x1000;
        bt_glob.sigFlags |= 2;
        return;
    }
    c->flags &= ~0x1000;
    if (!(c->flags & 0x80) && c->reg->mtu != 0x2a0) {
        p->data[0] = 1;
        p->data[1] = 2;
        le16_put(p->data + 2, c->reg->mtu);
        p->len += 4;
    }
    if (bt_l2confReq(c, p, 0) != 2)
        dl_insertTail(&bt_glob.sigq, &p->dl);
}

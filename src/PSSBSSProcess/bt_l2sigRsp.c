/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
struct bt_l2ch *bt_l2chById(unsigned char id) __asm__("FUN_082295e0");
void bt_l2timerStop(struct bt_l2ch *c) __asm__("FUN_08229c74");
void bt_l2chDeliver(struct bt_l2ch *c, unsigned char ev, unsigned short n) __asm__("FUN_082297c8");
void bt_l2chFree(struct bt_l2ch *c) __asm__("FUN_08229814");
void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
void bt_l2sigSent(struct bt_l2ch *c) __asm__("FUN_08229c08");

void bt_l2sigRsp(unsigned char *p, unsigned short len) __asm__("FUN_08228fcc");

void bt_l2sigRsp(unsigned char *p, unsigned short len)
{
    unsigned char code = p[0];
    unsigned char id = p[1];
    struct bt_l2ch *c;

    c = bt_l2chById(id);
    if (c == 0 || c->st == 0)
        return;
    bt_glob.sigPkt = p;
    bt_glob.ev.reg = c->reg;
    bt_glob.sigLen = len;
    bt_l2timerStop(c);
    c->id = 0;
    switch (code) {
    case 3:
        if (le16_get(p + 8) == 1)
            c->id = id;
        if (le16_get(p + 8) >= 2 || c->cid == le16_get(p + 6)) {
            bt_l2chEvent(c, 3);
            return;
        }
        break;
    case 5:
        if (c->cid == le16_get(p + 4)) {
            bt_l2chEvent(c, 5);
            return;
        }
        break;
    case 7:
        if (c->cid == le16_get(p + 6) && c->rcid == le16_get(p + 4)) {
            bt_l2chEvent(c, 7);
            return;
        }
        break;
    case 9:
        if (c->st != 8)
            return;
        c->st = 0;
        bt_glob.ev.pkt = (struct bt_l2pkt *)(p + 4);
        *(unsigned short *)&bt_glob.ev.fc = len;
        bt_l2chDeliver(c, 7, 0);
        bt_l2chFree(c);
        return;
    case 1:
        bt_l2chEvent(c, 1);
        return;
    default:
        return;
    }
    bt_l2sigSent(c);
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_lnkQueue(struct bt_lnk *l, struct dl *n) __asm__("FUN_08227a14");
void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
struct bt_l2ch *bt_l2chValid(unsigned short cid) __asm__("FUN_08229570");
struct bt_l2ch *bt_l2chByRid(unsigned char id, struct bt_lnk *l) __asm__("FUN_08229624");
struct bt_l2ch *bt_l2chNewPsm(unsigned short psm, unsigned short *st) __asm__("FUN_0822971c");
struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");

void bt_l2sigReq(unsigned char *p, unsigned short len, struct bt_lnk *l) __asm__("FUN_08229150");

void bt_l2sigReq(unsigned char *p, unsigned short len, struct bt_lnk *l)
{
    unsigned short st;
    unsigned char rsp[25];
    unsigned char code = p[0];
    unsigned short id = p[1];
    struct bt_l2ch *c;
    struct bt_l2pkt *pkt;

    if (id != 0 && (c = bt_l2chByRid(id, l)) != 0)
        return;
    bt_glob.sigPkt = p;
    bt_glob.sigLen = len;
    switch (code) {
    case 2:
        c = bt_l2chNewPsm(le16_get(p + 4), &st);
        if (c != 0) {
            c->rid = id;
            c->lnk = l;
            c->rcid = le16_get(p + 6);
            l->nch++;
            bt_l2chEvent(c, code);
            return;
        }
        bt_memset(rsp, 0, 25);
        rsp[0] = 3;
        rsp[1] = id;
        id = 12;
        rsp[2] = 8;
        rsp[4] = p[5];
        rsp[5] = p[4];
        rsp[6] = p[6];
        rsp[7] = p[7];
        le16_put(rsp + 8, st);
        break;
    case 4:
        c = bt_l2chValid(le16_get(p + 4));
        if (c != 0) {
            c->rid = id;
            bt_l2chEvent(c, 4);
            return;
        }
        bt_memset(rsp, 0, 25);
        rsp[0] = 1;
        rsp[1] = id;
        id = 10;
        rsp[2] = 6;
        rsp[4] = 2;
        rsp[6] = p[4];
        rsp[7] = p[5];
        break;
    case 6:
        c = bt_l2chValid(le16_get(p + 4));
        if (c != 0) {
            if (c->rcid != le16_get(p + 6))
                return;
            c->rid = id;
            bt_l2chEvent(c, 6);
            return;
        }
        bt_memset(rsp, 0, 25);
        rsp[0] = 1;
        rsp[1] = id;
        id = 10;
        rsp[2] = 6;
        rsp[4] = 2;
        rsp[6] = p[4];
        rsp[7] = p[5];
        rsp[8] = p[6];
        rsp[9] = p[7];
        break;
    case 8:
        bt_memset(rsp, 0, 25);
        rsp[0] = 9;
        rsp[1] = id;
        len = 0;
        id = len + 4;
        rsp[2] = len;
        bt_memcpy(rsp + 4, p + 4, len);
        break;
    case 10:
        if (le16_get(p + 4) == 1) {
            bt_memset(rsp, 0, 25);
            rsp[0] = 11;
            rsp[1] = id;
            id = 10;
            rsp[2] = 6;
            rsp[4] = p[4];
            rsp[5] = p[5];
            rsp[8] = 0xa0;
            rsp[9] = 2;
        } else {
            bt_memset(rsp, 0, 25);
            rsp[0] = 11;
            rsp[1] = id;
            id = 8;
            rsp[2] = 4;
            rsp[4] = p[4];
            rsp[5] = p[5];
            rsp[6] = 1;
        }
        break;
    default:
        bt_memset(rsp, 0, 25);
        rsp[0] = 1;
        rsp[1] = id;
        rsp[2] = 2;
        id = 6;
        break;
    }
    pkt = bt_l2pktGet(1);
    if (pkt == 0)
        return;
    pkt->cid = 1;
    pkt->flags |= 1;
    pkt->n = 1;
    id -= 4;
    bt_memcpy(pkt->data, rsp + id, 4);
    pkt->len = 4;
    pkt->extra = id;
    if (pkt->extra != 0)
        bt_memcpy(pkt->sig + 8 - id, rsp, id);
    bt_lnkQueue(l, &pkt->dl);
}

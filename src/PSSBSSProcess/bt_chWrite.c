/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
void bt_muxResume(unsigned char m) __asm__("FUN_081f7830");

int bt_chWrite(struct bt_ch *c, struct bt_muxTx *b) __asm__("FUN_081f3ee8");

int bt_chWrite(struct bt_ch *c, struct bt_muxTx *b)
{
    int ret = 1;

    if (!bt_chValid(c))
        return 18;
    if (b == 0)
        return 18;
    if (bt_glob.mux[c->f51].flags & 0x80) {
        if (b->len > bt_glob.dlc[c->f51][c->f52].ch->mtu - 1)
            return 18;
    } else if (b->len > bt_glob.dlc[c->f51][c->f52].ch->mtu)
        return 18;
    if (b->len != 0 && b->buf == 0)
        return 18;
    if (bt_chOpenTest(c) && c->st == 1) {
        b->f10 = c;
        dl_append((struct dl *)c->txq, &b->dl);
        ret = 2;
        bt_glob.mux[c->f51].txCnt++;
        if (!(bt_glob.mux[c->f51].flags & 8))
            bt_muxResume(c->f51);
    }
    return ret;
}

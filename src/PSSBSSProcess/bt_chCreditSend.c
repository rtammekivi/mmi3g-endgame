/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

struct bt_txFrame {
    struct dl dl;
    char pad8[4];
    unsigned short credits;
    char pade[2];
    int f10;
};

struct dl *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_muxSend(unsigned char m, unsigned char dlci, struct bt_txFrame *f) __asm__("FUN_081f6a28");
int bt_chSendMscSig(struct bt_ch *c, unsigned char sig, unsigned char brk, unsigned char type) __asm__("FUN_081f489c");

void bt_chCreditSend(struct bt_ch *c) __asm__("FUN_081f74bc");

void bt_chCreditSend(struct bt_ch *c)
{
    int ret = 0;
    unsigned char st = c->st;
    unsigned char *pm;
    unsigned char *pj;
    unsigned char df;
    unsigned char busy;
    struct bt_txFrame *f;
    struct dl *h;

    if (st != 1)
        return;
    pm = &c->f51;
    pj = &c->f52;
    if (!(bt_glob.dlc[*pm][*pj].flags & 0x80))
        return;
    if (bt_glob.mux[*pm].flags & 0x80) {
        if (c->f7a > 0 && c->f7a >= c->f7e
            && ((struct dl *)c->txq[0] == (struct dl *)c->txq || c->f7c == 0)) {
            h = &bt_glob.mux[*pm].txFree;
            if (h->next == h)
                return;
            f = (struct bt_txFrame *)dl_pop(h);
            f->f10 = st;
            f->credits = ret;
            ret = bt_muxSend(*pm, c->f53, f);
            if (ret != 2)
                dl_append(&bt_glob.mux[*pm].txFree, &f->dl);
        }
        return;
    }
    df = bt_glob.dlc[*pm][*pj].flags;
    if (df & 0x40)
        return;
    busy = df & 2;
    if (c->f7a <= 0) {
        if (c->f79 & 2)
            return;
        c->f79 |= 2;
        ret = bt_chSendMscSig(c, c->f79, 0, 2);
        if (ret != 2)
            return;
        if (!busy)
            bt_glob.dlc[*pm][*pj].flags &= ~2;
        bt_glob.dlc[*pm][*pj].flags |= 0x40;
    } else {
        if (!(c->f79 & 2))
            return;
        c->f79 &= ~2;
        ret = bt_chSendMscSig(c, c->f79, 0, 2);
        if (ret != 2)
            return;
        if (!busy)
            bt_glob.dlc[*pm][*pj].flags &= ~2;
        bt_glob.dlc[*pm][*pj].flags |= 0x40;
    }
}

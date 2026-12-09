/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

struct bt_txFrame {
    struct dl dl;
    char pad8[4];
    unsigned short credits;
};

struct dl *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_insertHead(struct dl *h, struct dl *n) __asm__("FUN_081ea130");
int bt_muxSend(unsigned char m, unsigned char dlci, struct bt_txFrame *f) __asm__("FUN_081f6a28");

static __inline__ int bt_muxTxReady(unsigned char m)
{
    struct bt_ch *c = (struct bt_ch *)((struct bt_dlc *)bt_glob.mux[m].f104)->ch;

    if (bt_glob.dlc[m][c->f52].flags & 0x80) {
        if (bt_glob.mux[m].flags & 0x80) {
            if (((struct bt_ch *)bt_glob.dlc[m][c->f52].ch)->f7c != 0)
                return 1;
            return 0;
        }
        return (bt_glob.dlc[m][c->f52].flags & 0x10) ? 0 : 1;
    }
    return 0;
}

void bt_muxTxNext(unsigned char m) __asm__("FUN_081f76a4");

void bt_muxTxNext(unsigned char m)
{
    struct dl *start = bt_glob.mux[m].f104;
    struct bt_ch *c;
    struct bt_dlc *d;
    struct bt_txFrame *f;

    while ((struct dl *)((struct bt_ch *)((struct bt_dlc *)bt_glob.mux[m].f104)->ch)->txq[0] == (struct dl *)((struct bt_ch *)((struct bt_dlc *)bt_glob.mux[m].f104)->ch)->txq || !bt_muxTxReady(m)) {
        bt_glob.mux[m].f104 = bt_glob.mux[m].f104->next;
        if (bt_glob.mux[m].f104 == &(bt_glob.mux + m)->dlcList)
            bt_glob.mux[m].f104 = bt_glob.mux[m].f104->next;
        if (bt_glob.mux[m].f104 == start) {
            bt_glob.mux[m].flags &= ~8;
            return;
        }
    }
    d = (struct bt_dlc *)bt_glob.mux[m].f104;
    c = (struct bt_ch *)d->ch;
    if (c->st == 1 && !(d->flags & 0x40)) {
        f = (struct bt_txFrame *)dl_pop((struct dl *)c->txq);
        if (bt_muxSend(m, ((struct bt_ch *)((struct bt_dlc *)bt_glob.mux[m].f104)->ch)->f53, f) == 2) {
            bt_glob.mux[m].f13c++;
            if ((bt_glob.mux[m].flags & 0x80) && f->credits != 0)
                ((struct bt_ch *)((struct bt_dlc *)bt_glob.mux[m].f104)->ch)->f7c--;
        } else {
            dl_insertHead((struct dl *)((struct bt_ch *)((struct bt_dlc *)bt_glob.mux[m].f104)->ch)->txq, &f->dl);
            bt_glob.mux[m].flags &= ~8;
            return;
        }
        bt_glob.mux[m].txCnt--;
    } else
        bt_glob.mux[m].flags &= ~8;
}

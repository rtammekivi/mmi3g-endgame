/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

void dl_insertHead(struct dl *h, struct dl *n) __asm__("FUN_081ea130");
void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
void bt_muxTimeout(struct bt_timer *t) __asm__("FUN_081f7dc0");

int bt_dlcAlloc(unsigned char m, unsigned char dlci, struct bt_ch *c, unsigned char *pj) __asm__("FUN_081f729c");

int bt_dlcAlloc(unsigned char m, unsigned char dlci, struct bt_ch *c, unsigned char *pj)
{
    unsigned int j = 0;
    int ret = 1;
    unsigned int i;
    struct dl *f;
    struct dl *q;
    struct dl *n;

    for (i = 16; i != 0; i--) {
        if (!(bt_glob.dlc[m][i - 1].flags & 1)) {
            j = i - 1;
            ret = 0;
        } else if (dlci == ((struct bt_ch *)bt_glob.dlc[m][i - 1].ch)->f53) {
            goto dup;
        }
    }
chk:
    if (ret == 0) {
        if (c->f54 & 2) {
            bt_timerStop(c->tmr, 1);
            c->f54 &= ~2;
        }
        *pj = j;
        bt_glob.mux[m].f100++;
        bt_glob.dlc[m][j].ch = (struct bt_dlcCh *)c;
        bt_glob.dlc[m][j].flags |= 1;
        c->f51 = m;
        c->f52 = j;
        c->f53 = dlci;
        c->tmr[0].cb = bt_muxTimeout;
        c->tmr[0].owner = (void *)(m << 8 | j);
        c->st = ret;
        c->f54 = 1;
        c->f79 = 0x8c;
        c->txq[0] = c->txq;
        c->txq[1] = c->txq;
        f = (&bt_glob.mux[m].dlcList)->next;
        if (f != &bt_glob.mux[m].dlcList) {
            q = f;
            while ((n = q->next) != &bt_glob.mux[m].dlcList) {
                if (!(c->f0e > ((struct bt_ch *)((struct bt_dlc *)q)->ch)->f0e))
                    break;
                q = n;
            }
        } else
            q = f;
        if (0) {
dup:
            ret = 5;
            goto chk;
        }
        dl_insertHead(q, &bt_glob.dlc[m][j].dl);
    }
    return ret;
}


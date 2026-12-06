/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern struct bt_sco bt_scos[1] __asm__("d_083d6ee8");

struct bt_sco *bt_scoAlloc(void) __asm__("FUN_081f1768");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_scoConnect(struct bt_sco **ps, struct bt_lnk *l, struct bt_scoParm *parm) __asm__("FUN_081f2428");

int bt_scoConnect(struct bt_sco **ps, struct bt_lnk *l, struct bt_scoParm *parm)
{
    struct bt_sco *s;
    unsigned char i;
    struct bt_sco *u;
    int j;
    unsigned int same;
    unsigned int other;

    if (l == 0 || (l->reg == 0 | ps == 0))
        return 18;
    for (i = 0; i < 1; i++) {
        struct bt_sco *t = &bt_scos[i];
        u = *ps;
        if (u == t) {
            if (u->st == 0)
                continue;
            if (u->st != 3)
                return 19;
            if (u->custom != 2)
                return 18;
            break;
        }
    }
    if (i >= 1) {
        same = 0;
        other = 0;
        for (j = 0; j < 1; j++) {
            if (bt_scos[j].st == 3) {
                if (l == bt_scos[j].lnk)
                    same = 1;
                else {
                    other++;
                    __asm__ volatile ("" : : "r" (u));
                }
            }
        }
        if (same > 2 || other > 1 || (other == 1 && same))
            return 12;
    }
    if (i >= 1) {
        s = bt_scoAlloc();
        if (s == 0)
            return 12;
        __asm__ volatile ("" : : : "r0");
        s->st = 1;
        *ps = s;
    } else
        s = *ps;
    s->busy = 36;
    s->custom = 2;
    s->lnk = l;
    s->parm.txBw = parm->txBw;
    s->parm.rxBw = parm->rxBw;
    s->parm.maxLat = parm->maxLat;
    s->parm.voice = parm->voice;
    s->parm.retrans = parm->retrans;
    s->parm.pktType = parm->pktType;
    dl_insertTail(&bt_glob.hq[1], &(*ps)->dl);
    bt_hciKick();
    return 2;
}

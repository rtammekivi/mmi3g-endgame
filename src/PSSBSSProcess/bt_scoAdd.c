/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=4 */
#include "btstack.h"

extern struct bt_sco bt_scos[1] __asm__("d_083d6ee8");
extern unsigned char bt_pageScanSt __asm__("d_083d8e6d");

struct bt_sco *bt_scoAlloc(void) __asm__("FUN_081f1768");
int bt_featTest(unsigned char bit) __asm__("FUN_081f1080");
int bt_scoConnect(struct bt_sco **ps, struct bt_lnk *l, struct bt_scoParm *parm) __asm__("FUN_081f2428");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_scoAdd(struct bt_sco **ps, struct bt_lnk *l, unsigned short pktType) __asm__("FUN_081f2568");

int bt_scoAdd(struct bt_sco **ps, struct bt_lnk *l, unsigned short pktType)
{
    struct bt_scoParm parm;
    struct bt_sco *s;
    unsigned int same;
    unsigned int other;
    int j;
    struct bt_glob *g = &bt_glob;

    if (l == 0 || (l->reg == 0 | ps == 0) || pktType == 0)
        return 18;
    same = 0;
    other = 0;
    for (j = 0; j < 1; j++) {
        s = &bt_scos[j];
        if (s->st == 3) {
            if (l == s->lnk)
                same = 1;
            else
                other++;
        }
    }
    if (same > 2 || other > 1 || (other == 1 && same))
        return 12;
    s = bt_scoAlloc();
    if (s == 0)
        return 12;
    if (bt_pageScanSt > 1 && bt_featTest(31)) {
        parm.txBw = 8000;
        parm.rxBw = 8000;
        parm.maxLat = 7;
        parm.voice = g->scoVoice;
        parm.retrans = 0;
        parm.pktType = 0x3c0;
        if (bt_featTest(11))
            parm.pktType |= 1;
        if (bt_featTest(12))
            parm.pktType |= 2;
        if (bt_featTest(13))
            parm.pktType |= 4;
        s->st = 0;
        return bt_scoConnect(ps, l, &parm);
    }
    s->st = 1;
    s->busy = 27;
    s->f26 = pktType;
    s->custom = 0;
    s->lnk = l;
    *ps = s;
    dl_insertTail(&bt_glob.hq[1], &s->dl);
    bt_hciKick();
    return 2;
}

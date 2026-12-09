/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
int bt_featTest(unsigned char bit) __asm__("FUN_081f1080");
struct bt_sco *bt_scoAlloc(void) __asm__("FUN_081f1768");

int bt_scoConnRequest(unsigned char ev, unsigned char *p) __asm__("FUN_081f17a0");

int bt_scoConnRequest(unsigned char ev, unsigned char *p)
{
    unsigned int i;
    struct bt_lnk *l;
    struct bt_sco *s;
    int fail;
    struct bt_lnk *k;

    for (i = 0; i < 7; i++) {
        l = &bt_glob.lnk[i];
        if (l->used == 3 && bt_os_memeq(l->addr, 6, p, 6))
            break;
    }
    if (i > 6)
        goto gy_0;
    if (l->reg == 0)
        goto gy_0;
    s = bt_scoAlloc();
    if (s == 0) {
        fail = 0;
        s = &bt_glob.sco1;
        if (s->st == 1 && l == (k = s->lnk)) {
            struct bt_glob *g = &bt_glob;

            if (g->cur != 0 && ((struct bt_hciCmd *)g->cur)->op == 27) {
                {
                    register char *b __asm__("r1") = (char *)&bt_glob.tmrCb - 32;
                    *(void **)(b + 32) = 0;
                }
                g->cur = 0;
                g->scoLnk = l;
                g->scoHandle = s->handle;
                g->scoP = s;
                g->f30 = 16;
                g->f31 = 0xf2;
                g->f34 = l->reg;
                ((struct bt_reg *)l->reg)->cb(&g->f30);
            }
        } else
            fail = 1;
        if (fail)
            goto gy_0;
        __asm__ ("" : : "r" (fail));
        __asm__ ("" : : "r" (fail));
    }
    s->lnk = l;
    s->st = 2;
    s->custom = p[9];
    bt_glob.scoLnk = l;
    bt_glob.scoHandle = s->handle;
    s->txIntv = p[3];
    s->retransWin = p[4];
    s->rxLen = le16_get(p + 5);
    s->txLen = le16_get(p + 7);
    bt_glob.scoParm = &s->txIntv;
    s->parm.txBw = 8000;
    s->parm.rxBw = 8000;
    s->parm.voice = bt_glob.scoVoice;
    s->parm.pktType = 0;
    if (s->custom == 2) {
        s->parm.maxLat = 7;
        s->parm.retrans = 0xff;
        if (bt_featTest(11))
            s->parm.pktType |= 1;
        if (bt_featTest(12))
            s->parm.pktType |= 2;
        if (bt_featTest(13))
            s->parm.pktType |= 4;
        if (bt_featTest(31))
            s->parm.pktType |= 8;
        if (bt_featTest(32))
            s->parm.pktType |= 0x10;
        if (bt_featTest(33))
            s->parm.pktType |= 0x20;
    } else {
        s->parm.maxLat = 7;
        s->parm.retrans = 0;
        if (bt_featTest(11))
            s->parm.pktType |= 1;
        if (bt_featTest(12))
            s->parm.pktType |= 2;
        if (bt_featTest(13))
            s->parm.pktType |= 4;
    }
    p += 9;
    bt_glob.scoParmP = &s->parm;
    bt_glob.scoP = s;
    bt_glob.f30 = 24;
    bt_glob.scoF44 = *p;
    bt_glob.f34 = l->reg;
    ((struct bt_reg *)l->reg)->cb(&bt_glob.f30);
    return 1;
gy_0:
    return 0;
}

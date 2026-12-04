/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int bt_scanParValid(unsigned short ival, unsigned short win) __asm__("FUN_081edbac");
int bt_addrEq4(unsigned short *a, unsigned short *b) __asm__("FUN_081ed9e4");
extern unsigned char bt_scanCur __asm__("d_083d8d96");
extern unsigned short bt_scanCurPar[4] __asm__("d_083d8d98");
extern unsigned char bt_scanBusy __asm__("d_083d8d85");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_scanInquiry(unsigned char mode, unsigned short *par) __asm__("FUN_081f00d4");

int bt_scanInquiry(unsigned char mode, unsigned short *par)
{
    unsigned short p[4];
    int ret;
    struct bt_glob *g;

    if (par == 0) {
        p[1] = (unsigned short)(int)par;
        p[2] = (unsigned short)(int)par;
        p[0] = (unsigned short)(int)par;
        p[3] = (unsigned short)(int)par;
    } else {
        memcpy(p, par, 8);
        ret = 18;
        if (p[0] || p[1] || p[2] || p[3] || !bt_scanParValid(0, 0) || !bt_scanParValid(p[2], p[3]))
            goto out;
    }
    if (mode != 0 && mode != 3 && mode != 19 && mode != 2 && mode != 1)
        return 18;
    ret = 22;
    if (bt_glob.hciState > 1)
        goto out;
    if (mode != 3) {
        if (mode == 19)
            bt_glob.codDevice |= 0x2000;
    } else
        bt_glob.codDevice &= ~0x2000;
    if (bt_scanCur == mode) {
        ret = 0;
        if (bt_addrEq4(p, bt_scanCurPar))
            goto out;
    }
    g = &bt_glob;
    if (bt_scanBusy) {
        g->key[1].valid = mode;
        memcpy(g->key[1].data, p, 8);
        ret = 0;
        goto out;
    }
    if (g->f50 & 12) {
        ret = 19;
        goto out;
    }
    g->f50 |= 4;
    g->scanNew.mode = 1;
    memcpy(g->scanNew.data, p, 8);
    g->scanNew.valid = mode;
    dl_insertTail(&g->hq[1], &g->scanNew.dl);
    bt_hciKick();
    ret = 2;
out:
    return ret;
}

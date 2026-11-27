/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_sniffPar {
    unsigned short maxIntv;
    unsigned short minIntv;
    unsigned short attempt;
    unsigned short timeout;
};

int bt_lnkModeCheck(struct bt_lnk *l, unsigned char op) __asm__("FUN_081ef658");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_lnkSniff(struct bt_lnk *l, struct bt_sniffPar *p) __asm__("FUN_081f0ef4");

int bt_lnkSniff(struct bt_lnk *l, struct bt_sniffPar *p)
{
    int ret;

    if (p->maxIntv == 0 || p->minIntv == 0 || p->minIntv > p->maxIntv || p->attempt == 0)
        return 18;
    ret = bt_lnkModeCheck(l, 20);
    if (ret == 0) {
        l->busy = 20;
        memcpy(&l->maxIntv, p, 8);
        dl_insertTail(&bt_glob.hq[1], &l->dl);
        bt_hciKick();
        ret = 2;
    }
    return ret;
}

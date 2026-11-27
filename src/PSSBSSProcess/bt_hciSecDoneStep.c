/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secReq {
    char pad0[0x8];
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
};

struct bt_hciTmr {
    char pad0[0x2c];
    int f2c;
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");

void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_lnkNotify42(struct bt_lnk *l) __asm__("FUN_081f28f8");
void bt_lnkSecRun(struct bt_lnk *l) __asm__("FUN_081f321c");

void bt_hciSecDoneStep(unsigned char step) __asm__("FUN_081f3680");

void bt_hciSecDoneStep(unsigned char step)
{
    ((struct bt_secReq *)bt_glob.cur)->busy = 0;
    switch (step) {
    case 3:
        goto out;
    case 1:
        bt_glob.f31 = 0;
        break;
    case 4:
        bt_glob.f31 = 0xf2;
        break;
    }
    {
        struct bt_glob *g = &bt_glob;

        if (bt_hciTmrA.f2c != 0)
            bt_lnkNotify42(((struct bt_secReq *)g->cur)->lnk);
        else {
            ((struct bt_secReq *)g->cur)->lnk->f78 |= 2;
            ((struct bt_secReq *)g->cur)->lnk->f7a = 0;
            bt_lnkSecRun(((struct bt_secReq *)g->cur)->lnk);
        }
    }
out:
    bt_hciClear();
}

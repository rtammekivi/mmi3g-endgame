/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    unsigned char addr[6];
};

struct bt_histKey {
    unsigned char addr[8];
    int type;
    unsigned char key[16];
    int f1c;
};

void bt_hciPinCmdDone(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081f3830");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_histLookup(const unsigned char *addr, struct bt_histKey *out) __asm__("FUN_081f0de8");
int bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciLinkKeyStep(unsigned char step) __asm__("FUN_081f2a64");

void bt_hciLinkKeyStep(unsigned char step)
{
    struct bt_histKey h;

    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciPinCmdDone;
        bt_glob.tmrEv = 14;
        bt_memcpy(&bt_glob.f63, ((struct bt_pinOp *)bt_glob.cur)->addr, 6);
        if (((struct bt_pinOp *)bt_glob.cur)->lnk && bt_histLookup(((struct bt_pinOp *)bt_glob.cur)->addr, &h) == 0) {
            ((struct bt_pinOp *)bt_glob.cur)->lnk->f79 = 8;
            ((struct bt_pinOp *)bt_glob.cur)->lnk->f7c = step;
            if (h.type) {
                ((struct bt_pinOp *)bt_glob.cur)->lnk->f7a = 2;
                ((struct bt_pinOp *)bt_glob.cur)->lnk->f7c = 2;
            }
            bt_memcpy(&bt_glob.f69, h.key, 16);
            bt_hciSend(0x40b, 22);
        } else
            bt_hciSend(0x40c, 6);
        return;
    case 3:
        if (bt_glob.f31)
            ((struct bt_pinOp *)bt_glob.cur)->lnk->f79 = 0;
        ((struct bt_pinOp *)bt_glob.cur)->busy = 0;
        break;
    }
    bt_hciClear();
}

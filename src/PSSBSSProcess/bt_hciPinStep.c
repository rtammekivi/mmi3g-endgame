/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    unsigned char addr[6];
    unsigned char pin[16];
    char pad26[2];
    unsigned char len;
};

void bt_hciPinCmdDone(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081f3830");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciPinStep(unsigned char step) __asm__("FUN_081f29ac");

void bt_hciPinStep(unsigned char step)
{
    switch (step) {
    case 1: {
        struct bt_lnk *l;

        bt_glob.tmrCb = (void *)bt_hciPinCmdDone;
        bt_glob.tmrEv = 14;
        bt_memcpy(&bt_glob.f63, ((struct bt_pinOp *)bt_glob.cur)->addr, 6);
        l = ((struct bt_pinOp *)bt_glob.cur)->lnk;
        if (l) {
            if (l->f79 == 4)
                l->f79 = 6;
            else
                l->f79 = 7;
            bt_glob.f69 = ((struct bt_pinOp *)bt_glob.cur)->len;
            bt_memcpy(&bt_glob.f69 + 1, ((struct bt_pinOp *)bt_glob.cur)->pin, ((struct bt_pinOp *)bt_glob.cur)->len);
            bt_hciSend(0x40d, 23);
        } else
            bt_hciSend(0x40e, 6);
        return;
    }
    case 3:
        ((struct bt_pinOp *)bt_glob.cur)->busy = 0;
        break;
    }
    bt_hciClear();
}

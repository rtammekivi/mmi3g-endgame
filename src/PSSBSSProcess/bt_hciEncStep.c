/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_encOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    char pad10[0x18];
    unsigned char on;
};

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_lnkEncDone(struct bt_lnk *l, unsigned char on) __asm__("FUN_081f32d8") __attribute__((nothrow));

void bt_hciEncStep(unsigned char step) __asm__("FUN_081f33f8");

void bt_hciEncStep(unsigned char step)
{
    struct bt_lnk *l;

    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        le16_put(&bt_glob.f63, ((struct bt_encOp *)bt_glob.cur)->lnk->handle);
        bt_glob.f65 = ((struct bt_encOp *)bt_glob.cur)->on;
        bt_hciSend(0x413, 3);
        return;
    case 3:
        ((struct bt_encOp *)bt_glob.cur)->busy = 0;
        l = ((struct bt_encOp *)bt_glob.cur)->lnk;
        bt_hciClear();
        if (bt_glob.f31)
            bt_lnkEncDone(l, 0);
        break;
    }
}

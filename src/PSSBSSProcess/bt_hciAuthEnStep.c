/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_authReq {
    struct dl dl;
    unsigned char busy;
    char pad9[0x1f];
    unsigned char mode;
    char pad29[3];
    int on;
};

struct bt_hciCodX {
    char pad0[0x20];
    int f20;
};

extern struct bt_hciCodX bt_hciCodX __asm__("d_083d8e28");

void bt_hciPinCmdDone(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081f3830");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_hciC22Step(void) __asm__("FUN_081f2944") __attribute__((nothrow));
void bt_hciAuthDone(void) __asm__("FUN_081f2e58");

void bt_hciAuthEnStep(unsigned char step) __asm__("FUN_081f2ef8");

void bt_hciAuthEnStep(unsigned char step)
{
    switch (step) {
    case 1: {
        unsigned char *m = &((struct bt_authReq *)bt_glob.cur)->mode;

        if (*m == 5) {
            *m = 4;
            bt_glob.f20d8 = step;
            bt_glob.f17a = step;
            bt_hciC22Step();
            return;
        }
        bt_glob.f17a = 0;
        bt_glob.tmrCb = (void *)bt_hciPinCmdDone;
        bt_glob.tmrEv = 14;
        if (*m == 4)
            bt_glob.f63 = step;
        else
            bt_glob.f63 = 0;
        bt_hciSend(0xc20, 1);
        return;
    }
    case 3:
        if (bt_glob.f17a == 0 && bt_glob.f31 == 0 && ((struct bt_authReq *)bt_glob.cur)->on == 1) {
            bt_glob.f17a = 1;
            bt_hciC22Step();
            return;
        }
        if (bt_glob.f17a == 1) {
            if (bt_glob.f31)
                bt_glob.f31 = 0;
            else if (((struct bt_authReq *)bt_glob.cur)->mode == 4 && ((struct bt_authReq *)bt_glob.cur)->on == 1)
                bt_glob.f20dc = ((struct bt_authReq *)bt_glob.cur)->on;
            else
                bt_hciCodX.f20 = 0;
        }
        ((struct bt_authReq *)bt_glob.cur)->busy = 0;
        bt_hciAuthDone();
        break;
    }
    bt_hciClear();
}

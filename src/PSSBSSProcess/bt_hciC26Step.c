/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_c26Req {
    struct dl dl;
    unsigned char busy;
    char pad9[0x13];
    void (*cb)(void *ev);
    unsigned short val;
};

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciC26Step(unsigned char step) __asm__("FUN_081f16d0");

void bt_hciC26Step(unsigned char step)
{
    struct bt_c26Req *r;

    if (step == 1) {
        r = bt_glob.cur;
        bt_glob.tmrCb = (void *)bt_hciCmdComplete;
        bt_glob.tmrEv = 14;
        (&bt_glob.f63)[0] = r->val;
        (&bt_glob.f63)[1] = r->val >> 8;
        bt_hciSend(0xc26, 2);
        return;
    }
    if ((unsigned char)(step - 3) <= 1) {
        r = bt_glob.cur;
        r->busy = 0;
        if (bt_glob.f31 == 0)
            bt_glob.scoVoice = r->val;
        bt_glob.f30 = 25;
        r->cb(&bt_glob.f30);
    }
    bt_hciClear();
}

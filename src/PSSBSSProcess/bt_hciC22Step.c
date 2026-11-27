/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_c22Req {
    char pad0[0x28];
    unsigned char mode;
    char pad29[3];
    int on;
};

void bt_hciPinCmdDone(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081f3830");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");

void bt_hciC22Step(void) __asm__("FUN_081f2944");

void bt_hciC22Step(void)
{
    struct bt_c22Req *r;

    bt_glob.tmrCb = (void *)bt_hciPinCmdDone;
    bt_glob.tmrEv = 14;
    bt_glob.f17a = 1;
    r = bt_glob.cur;
    if (r->mode == 4 && r->on == 1)
        bt_glob.f63 = 1;
    else
        bt_glob.f63 = 0;
    bt_hciSend(0xc22, 1);
}

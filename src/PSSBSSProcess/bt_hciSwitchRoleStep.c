/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_lnkChanged(struct bt_lnk *l) __asm__("FUN_081ee2f4");

void bt_hciSwitchRoleStep(unsigned char step) __asm__("FUN_081ee388");

void bt_hciSwitchRoleStep(unsigned char step)
{
    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        bt_memcpy(&bt_glob.f63, ((struct bt_lnk *)bt_glob.cur)->addr, 6);
        if (((struct bt_lnk *)bt_glob.cur)->role == 0)
            bt_glob.f69 = 1;
        else
            bt_glob.f69 = 0;
        bt_hciSend(0x80b, 7);
        return;
    case 3:
        if (bt_glob.f31) {
            bt_glob.reqSt = ((struct bt_lnk *)bt_glob.cur)->role;
            bt_lnkChanged(bt_glob.cur);
        }
        break;
    }
    bt_hciClear();
}

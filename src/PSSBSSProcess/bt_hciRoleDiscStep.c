/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciModeDone(int ev, int len, unsigned char *p) __asm__("FUN_081ee9fc");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_lnkChanged(struct bt_lnk *l) __asm__("FUN_081ee2f4");

void bt_hciRoleDiscStep(unsigned char step) __asm__("FUN_081eea70");

void bt_hciRoleDiscStep(unsigned char step)
{
    struct bt_lnk *l = (struct bt_lnk *)((char *)bt_glob.cur - 0x24);

    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciModeDone;
        bt_glob.tmrEv = 14;
        le16_put(&bt_glob.f63, l->handle);
        bt_hciSend(0x809, 2);
        return;
    case 4:
        l->role = l->role == 4;
    case 3:
        bt_glob.f20d4 = 0;
        bt_glob.reqSt = l->role;
        bt_lnkChanged(l);
        break;
    }
    bt_hciClear();
}

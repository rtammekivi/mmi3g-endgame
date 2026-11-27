/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_connReq {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    unsigned char addr[6];
    unsigned char role;
};

void bt_hciAcceptConn(unsigned char *addr, unsigned char role) __asm__("FUN_081ede14");
void bt_lnkConnDone(struct bt_lnk *l, unsigned char ev) __asm__("FUN_081eec28");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciAcceptStep(unsigned char step) __asm__("FUN_081eeecc");

void bt_hciAcceptStep(unsigned char step)
{
    struct bt_lnk *l;

    switch (step) {
    case 1:
        l = bt_glob.cur;
        if (l->busy == 31)
            bt_hciAcceptConn(((struct bt_connReq *)l)->addr, ((struct bt_connReq *)l)->role);
        else
            bt_hciAcceptConn(l->addr, l->acceptRole);
        return;
    case 3:
        if (bt_glob.f31) {
            l = bt_glob.cur;
            if (l->busy == 7)
                bt_lnkConnDone(l, 4);
        }
        break;
    }
    bt_hciClear();
}

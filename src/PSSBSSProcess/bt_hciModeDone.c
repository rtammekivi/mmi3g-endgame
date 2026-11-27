/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciModeReq {
    char pad0[0x1e];
    unsigned char mode;
};

void bt_hciModeDone(int ev, int len, unsigned char *p) __asm__("FUN_081ee9fc");

void bt_hciModeDone(int ev, int len, unsigned char *p)
{
    struct bt_hciModeReq *r = bt_glob.cur;
    unsigned short op = le16_get(p + 1);

    bt_glob.f31 = p[3];
    if (bt_glob.f20ec == op) {
        bt_glob.f20ec = 0;
        if (bt_glob.f31 == 0) {
            r->mode = p[6];
            bt_glob.f164(3);
        } else
            bt_glob.f164(4);
    }
}

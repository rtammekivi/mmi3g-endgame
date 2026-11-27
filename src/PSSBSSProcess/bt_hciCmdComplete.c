/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p)
{
    unsigned short op = 0;

    switch (ev) {
    case 14:
        op = le16_get(p + 1);
        bt_glob.f31 = p[3];
        break;
    case 15:
        op = le16_get(p + 2);
        bt_glob.f31 = p[0];
        break;
    }
    if (bt_glob.f20ec == op) {
        if (ev != 15 || p[0] != 0)
            bt_glob.f20ec = 0;
        if (bt_glob.f31 == 0)
            bt_glob.f164(3);
        else
            bt_glob.f164(4);
    }
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p)
{
    if (bt_glob.f20ec == le16_get(p + 2)) {
        bt_glob.f20ec = 0;
        bt_glob.f31 = p[0];
        bt_glob.f164(3);
    }
}

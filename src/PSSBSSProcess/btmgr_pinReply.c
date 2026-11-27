/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int bt_lnkPinReply(void *l, unsigned char *pin, unsigned char len, unsigned char x) __asm__("FUN_081f08ec");

int btmgr_pinReply(void *l, unsigned char *pin, unsigned char len) __asm__("FUN_082027e8");

int btmgr_pinReply(void *l, unsigned char *pin, unsigned char len)
{
    int ret = 0;

    if (btmgr.busy != 0)
        return 2;
    if (l == 0)
        return 3;
    if (bt_lnkPinReply(l, pin, len, 1) != 2)
        ret = 5;
    return ret;
}

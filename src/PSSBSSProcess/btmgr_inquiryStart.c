/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

void bt_devResetStates(void) __asm__("FUN_081e0780");
int bt_inqStart(unsigned int lap, unsigned char len, unsigned char num) __asm__("FUN_081eff60");

int btmgr_inquiryStart(void *cb, unsigned char num, unsigned char len) __asm__("FUN_08202338");

int btmgr_inquiryStart(void *cb, unsigned char num, unsigned char len)
{
    int ret = 0;

    if (btmgr.busy != 0)
        return 2;
    if (num == 0)
        return 3;
    if (len > 48)
        return 3;
    bt_devResetStates();
    if (len == 0)
        len = 8;
    switch (bt_inqStart(0x9e8b33, len, num)) {
    case 2:
        btmgr.inquiryCb = cb;
        btmgr.inquiryCount = 0;
        break;
    case 19:
        ret = 2;
        break;
    default:
        btmgr.inquiryCb = 0;
        ret = 5;
        break;
    }
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int bt_inqCancel(void) __asm__("FUN_081effd4");

int btmgr_inquiryCancel(void) __asm__("FUN_082023c4");

int btmgr_inquiryCancel(void)
{
    int ret = 0;

    if (btmgr.busy != 0)
        return 2;
    switch (bt_inqCancel()) {
    case 19:
        ret = 2;
        break;
    case 1:
        ret = 5;
        break;
    }
    return ret;
}

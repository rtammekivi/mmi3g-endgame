/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

int smlc_SetCmdStatus(unsigned short status) __asm__("FUN_080c4bf0");

int smlc_SetCmdStatus(unsigned short status)
{
    int ret = 1;

    if (smlc.flags & 8) {
        if ((smlc.flags >> 26) & 1) {
            switch (smlc.cmd) {
            case 0:
                if (smlc.itemStatus == 101) {
                    smlc.itemStatus = status;
                    ret = 0;
                }
                break;
            case 1:
            case 2:
            case 3:
            case 5:
                if (smlc.sess->status == 101) {
                    smlc.sess->status = status;
                    ret = 0;
                }
                break;
            case 4:
                break;
            }
        } else if (smlc.hasItem != 0 && status == 200)
            ret = 0;
    }
    if (ret == 0)
        smlc.flags &= ~0x04000008;
    smlc_Notify(14, 200);
    return ret;
}

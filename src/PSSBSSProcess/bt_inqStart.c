/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_inqStart(unsigned int lap, unsigned char len, unsigned char num) __asm__("FUN_081eff60");

int bt_inqStart(unsigned int lap, unsigned char len, unsigned char num)
{
    if (bt_glob.hciState > 1)
        return 22;
    if (bt_glob.f50 & 3)
        return 19;
    bt_glob.f50 |= 1;
    bt_glob.inqOp = 1;
    bt_glob.lap = lap;
    bt_glob.inqLen = len;
    bt_glob.inqNum = num;
    dl_insertTail(&bt_glob.hq[1], &bt_glob.inqReq);
    bt_hciKick();
    return 2;
}

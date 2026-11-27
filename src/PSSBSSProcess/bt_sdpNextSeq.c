/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned char bt_sdpNextSeq(void) __asm__("FUN_081f8ca4");

unsigned char bt_sdpNextSeq(void)
{
    if (++bt_glob.sdp.seq == 0)
        bt_glob.sdp.seq = 1;
    return bt_glob.sdp.seq;
}

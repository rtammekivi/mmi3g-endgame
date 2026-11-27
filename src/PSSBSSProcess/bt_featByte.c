/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned char bt_featByte(unsigned char i) __asm__("FUN_081f12cc");

unsigned char bt_featByte(unsigned char i)
{
    if (i > 7)
        return 0;
    return bt_glob.feat[i];
}

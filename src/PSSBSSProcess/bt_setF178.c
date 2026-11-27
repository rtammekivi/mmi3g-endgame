/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned char bt_setF178(unsigned char v) __asm__("FUN_081f0824");

unsigned char bt_setF178(unsigned char v)
{
    unsigned char old = bt_glob.f178;

    bt_glob.f178 = v;
    return old;
}

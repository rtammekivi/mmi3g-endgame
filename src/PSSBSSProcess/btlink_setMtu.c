/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

void btlink_setMtu(unsigned short mtu) __asm__("FUN_081d53b0");

void btlink_setMtu(unsigned short mtu)
{
    btlink_mtu = mtu;
}

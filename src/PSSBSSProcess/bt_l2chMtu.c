/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_l2chValid(unsigned short cid) __asm__("FUN_08229570");
unsigned short bt_l2chMtu(unsigned short cid) __asm__("FUN_082279c0");

unsigned short bt_l2chMtu(unsigned short cid)
{
    if (bt_l2chValid(cid) == 0 || bt_glob.l2ch[cid - 0x40].st != 5)
        return 0;
    else
        return bt_glob.l2ch[cid - 0x40].mtu;
}

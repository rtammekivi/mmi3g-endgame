/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "btmgr.h"

int btmgr_evToState(unsigned char ev, const unsigned char *addr) __asm__("FUN_08201170");

int btmgr_evToState(unsigned char ev, const unsigned char *addr)
{
    int owner;
    int *state;

    if (btmgr_devFind(addr, &owner, &state) == 0)
        return 0;
    if (owner != 1)
        return 0;
    switch (ev) {
    case 8:
    case 19:
        return 2;
    case 2:
        return *state == 1 ? 2 : 1;
    default:
        return 0;
    }
}

void btmgr_cmdDone(void) __asm__("FUN_082011d4");

void btmgr_cmdDone(void)
{
}

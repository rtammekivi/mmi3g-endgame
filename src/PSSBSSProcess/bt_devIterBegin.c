/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void bt_devIterBegin(void) __asm__("FUN_081e07ec");

void bt_devIterBegin(void)
{
    for (bt_devIter = 0; bt_devIter < 40 && (bt_devs[bt_devIter].state - 1 > 1 || bt_devs[bt_devIter].f12c == 1); bt_devIter++)
        ;
}

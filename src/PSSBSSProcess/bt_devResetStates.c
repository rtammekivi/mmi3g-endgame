/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void bt_devResetStates(void) __asm__("FUN_081e0780");

void bt_devResetStates(void)
{
    int changed = 0;
    unsigned i;

    for (i = 0; i < bt_devCount; i++)
        if (bt_devs[i].state <= 1) {
            bt_devs[i].state = 0;
            changed = 1;
        }
    if (changed)
        bt_devNotify(0);
}

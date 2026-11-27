/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

int bt_stackReset(void) __asm__("FUN_08202180");

int bt_resetAll(void) __asm__("FUN_081d78e0");

int bt_resetAll(void)
{
    unsigned i;

    bt_stackReset();
    for (i = 0; i < 18; i++)
        if (bt_services[i].reset && bt_services[i].value == 1)
            bt_services[i].reset();
    for (i = 0; i < 5; i++)
        if (bt_entries[i].f4)
            bt_entries[i].f4(i);
    return 0;
}

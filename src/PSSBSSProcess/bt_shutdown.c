/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

int bt_stackStop(void) __asm__("FUN_08202098");
int bt_stackStopped(void) __asm__("FUN_08202114");

int bt_shutdown(void) __asm__("FUN_081d7830");

int bt_shutdown(void)
{
    unsigned i;

    if (bt_handlers.pad[0] == 0)
        return 5;
    bt_stackStop();
    for (i = 0; bt_profiles[i].name; i++)
        bt_historyClose(&bt_profiles[i]);
    for (i = 0; i < 18; i++)
        bt_profileDisable(&bt_services[i]);
    bt_handlers.pad[0] = 0;
    bt_stackStopped();
    return 0;
}

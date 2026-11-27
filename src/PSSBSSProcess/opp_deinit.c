/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

int opp_connDestroy(int *handle) __asm__("FUN_08210068");

int opp_deinit(void) __asm__("FUN_081de610");

int opp_deinit(void)
{
    int ret = 0;
    unsigned i;

    if (opp_active != 0) {
        for (i = 0; i < 1; i++)
            if (opp_conns[i].state == 1)
                ret = 5;
        if (ret != 0)
            return ret;
        for (i = 0; i < 1; i++)
            if (opp_connDestroy(&opp_conns[i].handle) != 0)
                ret = 5;
        opp_active = 0;
    }
    return ret;
}

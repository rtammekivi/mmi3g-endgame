/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

int sdap_connDestroy(int *handle) __asm__("FUN_08210594");

int sdap_deinit(void) __asm__("FUN_081deb58");

int sdap_deinit(void)
{
    int ret = 0;
    unsigned i;

    if (sdap_active != 0) {
        for (i = 0; i < 2; i++)
            if (sdap_connDestroy(&sdap_conns[i].handle) != 0)
                ret = 5;
        sdap_active = 0;
    }
    return ret;
}

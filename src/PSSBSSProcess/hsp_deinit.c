/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

int hsp_connDestroy(int *handle) __asm__("FUN_0820d954");

int hsp_deinit(void) __asm__("FUN_081ddc24");

int hsp_deinit(void)
{
    int ret = 0;
    unsigned i;

    if (hsp_active != 0) {
        for (i = 0; i < 2; i++)
            if (hsp_conns[i].state == 1) {
                ret = 5;
                break;
            }
        if (ret == 0) {
            for (i = 0; i < 2; i++)
                if (hsp_connDestroy(&hsp_conns[i].handle) != 0)
                    ret = 5;
            hsp_active = 0;
        }
    }
    return ret;
}

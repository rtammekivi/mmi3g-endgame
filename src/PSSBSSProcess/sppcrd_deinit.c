/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

int crdser_destroy(int *pp) __asm__("FUN_082122d8");

int sppcrd_deinit(void) __asm__("FUN_081dff38");

int sppcrd_deinit(void)
{
    int ret = 0;
    unsigned i;

    if (sppcrd_active != 0) {
        for (i = 0; i < 2; i++) {
            if (sppcrd_conns[i].state == 1) {
                ret = 5;
                break;
            }
        }
        if (ret == 0) {
            for (i = 0; i < 2; i++)
                if (sppcrd_conns[i].handle != 0)
                    if (crdser_destroy(&sppcrd_conns[i].handle) != 0)
                        ret = 5;
            sppcrd_active = 0;
        }
    }
    return ret;
}

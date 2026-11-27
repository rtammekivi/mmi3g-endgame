/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int hist_get(unsigned i, void *out) __asm__("FUN_081e0fd4");

int bt_histGet(unsigned i, void *out) __asm__("FUN_081f0ed4");

int bt_histGet(unsigned i, void *out)
{
    int ret = 18;

    if (out)
        ret = hist_get(i, out);
    return ret;
}

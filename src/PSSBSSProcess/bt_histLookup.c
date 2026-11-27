/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int hist_lookup(const unsigned char *addr, void *out) __asm__("FUN_081e18d4");

int bt_histLookup(const unsigned char *addr, void *out) __asm__("FUN_081f0de8");

int bt_histLookup(const unsigned char *addr, void *out)
{
    int ret;

    if (addr == 0 || out == 0)
        ret = 18;
    else
        ret = hist_lookup(addr, out);
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

extern char hist_table[20][32] __asm__("d_083bc9f4");
extern unsigned hist_count __asm__("d_083b6e88");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

int hist_get(unsigned i, void *out) __asm__("FUN_081e0fd4");

int hist_get(unsigned i, void *out)
{
    if (i >= hist_count)
        return 1;
    memcpy(out, hist_table[i], 32);
    return 0;
}

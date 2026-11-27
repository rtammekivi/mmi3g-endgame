/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

extern unsigned char hist_table[20][32] __asm__("d_083bc9f4");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int hist_find(const unsigned char *addr, unsigned *idx) __asm__("FUN_081e179c");

int hist_lookup(const unsigned char *addr, void *out) __asm__("FUN_081e18d4");

int hist_lookup(const unsigned char *addr, void *out)
{
    int ret = 1;
    unsigned idx;

    if (hist_find(addr, &idx)) {
        memcpy(out, hist_table[idx], 32);
        ret = 0;
    }
    return ret;
}

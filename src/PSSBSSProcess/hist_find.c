/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

extern unsigned char hist_table[20][32] __asm__("d_083bc9f4");
extern unsigned hist_count __asm__("d_083b6e88");

int hist_find(const unsigned char *addr, unsigned *idx) __asm__("FUN_081e179c");

int hist_find(const unsigned char *addr, unsigned *idx)
{
    int found = 0;
    unsigned i;

    for (i = 0; i < hist_count && found == 0; i++)
        if (StarRec_PAL_memcmp(addr, hist_table[i], 6) == 0) {
            *idx = i;
            found = 1;
        }
    return found;
}

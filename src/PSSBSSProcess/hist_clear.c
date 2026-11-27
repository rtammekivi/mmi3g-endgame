/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

extern char hist_table[0x280] __asm__("d_083bc9f4");
extern int hist_count __asm__("d_083b6e88");

void hist_clear(void) __asm__("FUN_081e0fa8");

void hist_clear(void)
{
    StarRec_PAL_memset(hist_table, 0, sizeof hist_table);
    hist_count = 0;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hist.h"

struct hist_entry *history_get(unsigned i) __asm__("FUN_081e11b8");

struct hist_entry *history_get(unsigned i)
{
    if (i < hist_entryCount)
        return &hist_entries[i];
    return 0;
}

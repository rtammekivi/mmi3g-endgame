/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hist.h"

unsigned history_count(void) __asm__("FUN_081e11a0");

unsigned history_count(void)
{
    return hist_entryCount;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

extern int hist_busy __asm__("d_083b6eac");

int hist_save(void) __asm__("FUN_081e1770");

int hist_save(void)
{
    if (hist_busy && db_save())
        return 1;
    return 0;
}

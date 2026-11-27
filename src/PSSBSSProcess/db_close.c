/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "db.h"

int db_close(void) __asm__("FUN_081e1de4");

int db_close(void)
{
    int ret = 0;

    if (db_open == 1) {
        if (db_save() == 0)
            ret = 1;
        hist_clear();
        db_open = 0;
        db_deinit();
    }
    return ret;
}

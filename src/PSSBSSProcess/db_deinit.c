/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "db.h"

int db_deinit(void)
{
    if (hist_busy == 1 && db_open == 0) {
        bt_devClearAll();
        db_stopThread();
        hist_busy = 0;
    }
    return 1;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "db.h"

int db_init(void) __asm__("FUN_081e1e30");

int db_init(void)
{
    int ret = 1;

    if (hist_busy == 0 && db_open == 0) {
        StarRec_PAL_memset(bt_devs, 0, sizeof bt_devs);
        bt_devCount = 0;
        db_buf = 0;
        if (StarRec_PAL_MutexInit(&db_mutex) != 0 || StarRec_PAL_SemaInit(&db_sema, 0) != 0
            || StarRec_PAL_ThreadInit(&db_thread, "DatabaseStoreThread", 3) != 0
            || StarRec_PAL_ThreadCreate(db_thread, db_threadMain, 0) != 0)
            ret = 0;
        else
            hist_busy = ret;
        if (ret == 0)
            db_stopThread();
    }
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "db.h"

void db_stopThread(void)
{
    if (db_thread) {
        StarRec_PAL_MutexWait(db_mutex);
        if (db_buf)
            dynbuf_free(db_buf);
        db_buf = 0;
        StarRec_PAL_MutexSignal(db_mutex);
        StarRec_PAL_SemaSignal(db_sema);
        StarRec_PAL_ThreadWait(db_thread, 0);
        StarRec_PAL_ThreadDeInit(&db_thread);
    }
    if (db_mutex)
        StarRec_PAL_MutexDeInit(&db_mutex);
    if (db_sema)
        StarRec_PAL_SemaDeInit(&db_sema);
}

#include "trk.h"

int trk_rm(void *db, uint64_t sid)
{
    struct sql_arg args[1];
    struct trk_session *t;
    int rc;

    if (sid == 0) {
        errno = EINVAL;
        return -1;
    }
    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    pthread_rwlock_unlock(&trk_rwlock);
    if (t) {
        MME_LOG(2, "trk_rm", 794, 0, "Tried to delete a tracksesssion(%llu) that is currently in use", sid);
        errno = EBUSY;
        return -1;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &sid;
    rc = sql_lock(db, 3);
    if (rc != -1)
        rc = sql_exec(db, 148, "DELETE FROM trksessions WHERE trksessionid=?1;", args, 1, NULL);
    if (rc != -1)
        rc = sql_exec(db, 149, "UPDATE mediastores SET trksessionid=0 WHERE trksessionid=?1;", args, 1, NULL);
    if (rc != -1)
        rc = sql_exec(db, 150, "DELETE FROM trksessionview WHERE trksessionid=?1;", args, 1, NULL);
    if (rc != -1) {
        sql_commit(db);
        return 0;
    }
    sql_rollback(db);
    MME_LOG(2, "trk_rm", 824, 0, "Error removing tracksession %llu", sid);
    return -1;
}

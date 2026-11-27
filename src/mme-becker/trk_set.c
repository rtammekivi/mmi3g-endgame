#include "trk.h"

int trk_set(void **db, uint64_t ccid, int *random, uint64_t sid, int *repeat, int *mode)
{
    struct trk_session *t;
    struct trk_session *c;
    struct sql_arg args[2];
    uint64_t old;
    void *res;
    char *err;
    int rc;

    pthread_rwlock_rdlock(&trk_rwlock);
    if (trk_find(sid)) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_set", 960, 0, "Tried to set a trksession(%llu) that is already in use", sid);
        errno = EBUSY;
        return -1;
    }
    c = trk_findcc(ccid);
    old = c ? c->sid : 0;
    pthread_rwlock_unlock(&trk_rwlock);
    if (sid == 0) {
        struct sql_arg a;

        a.idx = 1;
        a.type = 1;
        a.value = ccid;
        a.len = 8;
        a.data = &a.value;
        if (sql_exec(db, 145, "UPDATE controlcontexts    SET trksessionid=0  WHERE ccid=?1;", &a, 1, NULL) == -1) {
            MME_LOG(2, "trk_set", 983, 0, "Error clearing the trksessionid for ccid %llu", ccid);
            return -1;
        }
        trk_unload(db, old);
        *mode = 0;
        return 1;
    }
    t = trk_load(db, ccid, sid, 0);
    if (t == NULL)
        return -1;
    if (sql_lock(db, 3) == -1) {
        trk_free(t);
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "trk_set", 1017, 0, "Error checking for unique trksessionid (%lld) for ccid (%lld) (qdb error: %s)", sid, ccid, err ? err : (char *)0x08216340);
        return -1;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &sid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &ccid;
    rc = sql_exec(db, 152, "UPDATE controlcontexts   SET trksessionid=?1 WHERE ccid=?2   AND NOT EXISTS       (SELECT ccid          FROM controlcontexts         WHERE ccid != ?2           AND trksessionid = ?1         LIMIT 1);", args, 2, NULL);
    if (rc != -1)
        rc = sql_exec(db, 153, "SELECT random, repeat, mode  FROM trksessions WHERE trksessionid =        (SELECT trksessionid          FROM controlcontexts         WHERE ccid=?2           AND trksessionid=?1         LIMIT 1);", args, 2, &res);
    if (rc == -1) {
        trk_free(t);
        MME_LOG(2, "trk_set", 1053, 0, "Error setting new trksessionid (%lld) for ccid (%lld)", sid, ccid);
        sql_rollback(db);
        return -1;
    }
    if (qdb_rows(res) != 1) {
        trk_free(t);
        sql_rollback(db);
        qdb_freeresult(res);
        MME_LOG(2, "trk_set", 1068, 0, "trksessionid(%lld) non existant or already in use", sid);
        errno = EINVAL;
        return -1;
    }
    if (sql_commit(db) == -1) {
        trk_free(t);
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "trk_set", 1078, 0, "Error commiting tracksession change. ccid=%lld, trksessionid=%lld (qdb error: %s)", ccid, sid, err ? err : (char *)0x08216340);
        qdb_freeresult(res);
        return -1;
    }
    trk_unload(db, old);
    pthread_rwlock_wrlock(&trk_rwlock);
    LIST_INSERT_HEAD(&trk_sessions, t, link);
    pthread_rwlock_unlock(&trk_rwlock);
    pthread_cond_signal(&trk_cond);
    if (!trksessionview_autowrite)
        ntfy_add_event(ccid, 1, 0x2b, &sid, 8);
    *random = *(int *)qdb_cell(res, 0, 0);
    *repeat = *(int *)qdb_cell(res, 0, 1);
    *mode = *(int *)qdb_cell(res, 0, 2);
    qdb_freeresult(res);
    return 1;
}

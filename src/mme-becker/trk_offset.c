#include "trk.h"

int trk_offsettofid(void *db, uint64_t sid, uint64_t offset, uint64_t *fid)
{
    struct trk_session *t;
    struct sql_arg args[2];
    void *res;
    int random;
    int rc;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || fid == NULL || offset >= t->total) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_offsettofid", 1670, 0, "Invalid parameter: trksessionid=%llu, offset=%llu, fid=%p", sid, offset, fid);
        errno = EINVAL;
        return -1;
    }
    if (t->table) {
        if (!t->random)
            *fid = t->table[offset].fid;
        else
            *fid = t->table[t->table[offset].ridx].fid;
        pthread_rwlock_unlock(&trk_rwlock);
        return 0;
    }
    random = t->random;
    pthread_rwlock_unlock(&trk_rwlock);
    memset(args, 0, sizeof args);
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = sid;
    args[0].len = 8;
    args[0].data = &args[0].value;
    {
        struct sql_arg *a = &args[1];

        a->idx = 2;
        a->type = 1;
        a->value = offset;
        a->len = 8;
        a->data = &a->value;
    }
    if (random)
        rc = sql_exec(db, 139, "SELECT fid   FROM trksessionview  WHERE trksessionid=?1  ORDER BY randomid  LIMIT 1 OFFSET ?2;", args, 2, &res);
    else
        rc = sql_exec(db, 138, "SELECT fid   FROM trksessionview  WHERE trksessionid=?1  ORDER BY sequentialid  LIMIT 1 OFFSET ?2;", args, 2, &res);
    if (rc == -1) {
        pthread_rwlock_unlock(&trk_rwlock);
        return -1;
    }
    if (qdb_rows(res) != 1) {
        qdb_freeresult(res);
        MME_LOG(2, "trk_offsettofid", 1716, 0, "Didn't get any rows when calculating fid!");
        errno = ENODATA;
        return -1;
    }
    *fid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return 0;
}

int trk_findoffset(void *db, uint64_t sid, uint64_t fid, uint64_t *offset)
{
    struct trk_session *t;
    struct sql_arg args[2];
    void *res;
    int random;
    int rc;

    pthread_rwlock_wrlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_findoffset", 1741, 0, "Could not find trksessionid %llu in cache", sid);
        errno = EINVAL;
        return -1;
    }
    random = t->random;
    if (t->table) {
        int i;

        for (i = 0; i < t->total; i++) {
            if (t->table[i].fid == fid) {
                if (t->random)
                    *offset = t->table[i].rpos;
                else
                    *offset = i;
                pthread_rwlock_unlock(&trk_rwlock);
                return 0;
            }
        }
        return -1;
    }
    pthread_rwlock_unlock(&trk_rwlock);
    memset(args, 0, sizeof args);
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = sid;
    args[0].len = 8;
    args[0].data = &args[0].value;
    {
        struct sql_arg *a = &args[1];

        a->idx = 2;
        a->type = 1;
        a->value = fid;
        a->len = 8;
        a->data = &a->value;
    }
    if (random)
        rc = sql_exec(db, 144, "SELECT count(fid)   FROM trksessionview  WHERE randomid < \t    (SELECT randomid FROM trksessionview WHERE trksessionid=?1 AND fid=?2)    AND trksessionid=?1  ORDER BY randomid;", args, 2, &res);
    else
        rc = sql_exec(db, 143, "SELECT count(fid)   FROM trksessionview  WHERE sequentialid < \t    (SELECT sequentialid FROM trksessionview WHERE trksessionid=?1 AND fid=?2)    AND trksessionid=?1  ORDER BY sequentialid;", args, 2, &res);
    if (rc == -1)
        return rc;
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "trk_findoffset", 1794, 0, "Could not calculate offset for trksession %llu, id %llu", sid, fid);
        qdb_freeresult(res);
        return -1;
    }
    *offset = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return 0;
}

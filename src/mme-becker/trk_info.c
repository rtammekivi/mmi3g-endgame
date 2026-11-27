#include "trk.h"

int trk_getinfo(void *db, uint64_t sid, uint64_t *offset, uint64_t *total, int *random, int *repeat, int *mode)
{
    struct trk_session *t;
    struct sql_arg args[1];
    void *res;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t) {
        if (offset)
            *offset = t->offset + 1;
        if (total)
            *total = t->total;
        if (random)
            *random = t->random;
        if (repeat)
            *repeat = t->repeat;
        if (mode)
            *mode = t->mode;
        pthread_rwlock_unlock(&trk_rwlock);
        return 1;
    }
    pthread_rwlock_unlock(&trk_rwlock);
    if (db == NULL) {
        errno = EINVAL;
        return -1;
    }
    if (offset)
        *offset = 0;
    if (total)
        *total = 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &sid;
    if (sql_exec(db, 154, "SELECT coalesce(track_offset, 0), 0, random, repeat, mode  FROM trksessions WHERE trksessionid=?1;", args, 1, &res) == -1) {
        MME_LOG(2, "trk_getinfo", 1176, 0, "Could not get trksession info for %lld", sid);
        return -1;
    }
    if (qdb_rows(res) < 1) {
        MME_LOG(2, "trk_getinfo", 1181, 0, "Error not enough rows for trksession %lld", sid);
        qdb_freeresult(res);
        return -1;
    }
    if (offset)
        *offset = *(uint64_t *)qdb_cell(res, 0, 0) + 1;
    if (total)
        *total = *(uint64_t *)qdb_cell(res, 0, 1);
    if (random)
        *random = *(int *)qdb_cell(res, 0, 2);
    if (repeat)
        *repeat = *(int *)qdb_cell(res, 0, 3);
    if (mode)
        *mode = *(int *)qdb_cell(res, 0, 4);
    qdb_freeresult(res);
    return 1;
}

int _gettrksession(void *db, uint64_t sid, uint64_t *offset, uint64_t *total, char *statement, short *mode) __asm__("FUN_081a8de0");

int _gettrksession(void *db, uint64_t sid, uint64_t *offset, uint64_t *total, char *statement, short *mode)
{
    struct trk_session *t;
    struct sql_arg args[1];
    void *res;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t) {
        if (offset)
            *offset = t->offset;
        if (total)
            *total = t->total;
        if (statement)
            strncpy(statement, t->statement, 8000);
        if (mode)
            *mode = t->mode;
        pthread_rwlock_unlock(&trk_rwlock);
        return 0;
    }
    pthread_rwlock_unlock(&trk_rwlock);
    if (offset)
        *offset = 0;
    if (total)
        *total = 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &sid;
    if (sql_exec(db, 155, "SELECT track_offset, 0, statement, mode FROM trksessions WHERE trksessionid=?1;", args, 1, &res) == -1) {
        MME_LOG(2, "_gettrksession", 1255, 0, "Error getting tracksession info.");
    } else {
        if (qdb_rows(res) == 1) {
            if (offset)
                *offset = *(uint64_t *)qdb_cell(res, 0, 0);
            if (total)
                *total = *(uint64_t *)qdb_cell(res, 0, 1);
            if (statement)
                strncpy(statement, qdb_cell(res, 0, 2), 8000);
            if (mode)
                *mode = *(short *)qdb_cell(res, 0, 3);
            qdb_freeresult(res);
            return 0;
        }
        errno = EINVAL;
        qdb_freeresult(res);
    }
    return -1;
}

int trk_isempty(uint64_t sid)
{
    struct trk_session *t;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || t->total == 0) {
        pthread_rwlock_unlock(&trk_rwlock);
        if (t == NULL)
            MME_LOG(2, "trk_isempty", 1296, 0, "Couldn't find trksessionid %llu in cache", sid);
        return 1;
    }
    pthread_rwlock_unlock(&trk_rwlock);
    return 0;
}

int trk_containsid(void **db, uint64_t sid, uint64_t fid)
{
    char statement[8000];
    short mode = -1;
    void *res;
    char *err;
    int rc;

    if (_gettrksession(db, sid, NULL, NULL, statement, &mode) == 0) {
        if (mode == 0)
            rc = qdb_statement(*db, "SELECT fid FROM (%s) WHERE fid = %llu LIMIT 1;", statement, fid);
        else
            rc = qdb_statement(*db, "SELECT bid FROM (%s) WHERE bid = %llu LIMIT 1;", statement, fid);
        if (rc == -1) {
            err = qdb_geterrmsg(*db);
            MME_LOG(171, "trk_containsid", 1330, 0, "Error checking if tracksession contains id. (qdb error: %s)", err ? err : (char *)0x08216340);
            return 0;
        }
        res = qdb_getresult(*db);
        if (res == NULL) {
            err = qdb_geterrmsg(*db);
            MME_LOG(171, "trk_containsid", 1336, 0, "Error checking if tracksession contains id. (qdb error: %s)", err ? err : (char *)0x08216340);
            return 0;
        }
        if (qdb_rows(res) == 1) {
            qdb_freeresult(res);
            return 1;
        }
        qdb_freeresult(res);
    }
    return 0;
}


int trk_getfid(void *db, uint64_t sid, uint64_t *fids, int64_t start, int *numfids, int flags)
{
    struct sql_arg args[3];
    uint64_t pos;
    void *res = NULL;
    struct trk_session *t;
    uint64_t cnt;
    int rnd = flags & 1;
    int rc;
    int i;
    int n;
    int m;

    if (fids == NULL || numfids == NULL || *numfids == 0) {
        MME_LOG(2, "trk_getfid", 1375, 0, "Invalid param: fids = %p, numfids = %p", fids, numfids);
        errno = EINVAL;
        return -1;
    }
    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_getfid", 1384, 0, "Could not find trksessionid(%llu) in cache", sid);
        errno = EINVAL;
        return -1;
    }
    pos = (flags & 2) ? t->offset : 0;
    if (trk_step(t->total, start, (flags & 4) ? 0 : t->repeat, &pos) == -1) {
        pthread_rwlock_unlock(&trk_rwlock);
        if (verbose > 0)
            MME_LOG(5, "trk_getfid", 1401, 1, (char *)0x082167d4);
        return -1;
    }
    if (t->repeat != 1)
        cnt = *numfids;
    else
        cnt = 1;
    if (t->table) {
        rc = 0;
        for (i = 0; i < *numfids && rc == 0; i++) {
            if (t->random == 0)
                fids[i] = t->table[pos].fid;
            else
                fids[i] = t->table[t->table[pos].ridx].fid;
            rc = trk_step(t->total, 1, rnd ? t->repeat : 0, &pos);
        }
        *numfids = i;
        pthread_rwlock_unlock(&trk_rwlock);
        return 0;
    }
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
        a->value = cnt;
        a->len = 8;
        a->data = &a->value;
    }
    {
        struct sql_arg *a = &args[2];

        a->idx = 3;
        a->type = 1;
        a->value = pos;
        a->len = 8;
        a->data = &a->value;
    }
    if (t->random)
        rc = sql_exec(db, 136, "SELECT fid   FROM trksessionview  WHERE trksessionid=?1  ORDER BY randomid  LIMIT ?2 OFFSET ?3;", args, 3, &res);
    else
        rc = sql_exec(db, 135, "SELECT fid   FROM trksessionview  WHERE trksessionid=?1  ORDER BY sequentialid  LIMIT ?2 OFFSET ?3;", args, 3, &res);
    if (rc == -1 || res == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_getfid", 1449, 0, "Error selecting next track(s)");
        return -1;
    }
    n = qdb_rows(res);
    if (n <= 0) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_getfid", 1456, 0, "Error.  No rows when getting next track(s).");
        errno = ENODATA;
        qdb_freeresult(res);
        return -1;
    }
    for (i = 0; i < n; i++)
        fids[i] = *(uint64_t *)qdb_cell(res, i, 0);
    qdb_freeresult(res);
    res = NULL;
    if (n == *numfids || t->repeat == 0 || rnd == 0) {
        pthread_rwlock_unlock(&trk_rwlock);
        *numfids = n;
        return 0;
    }
    if (t->repeat == 1) {
        pthread_rwlock_unlock(&trk_rwlock);
        for (i = 1; i < *numfids; i++)
            fids[i] = fids[0];
        return 0;
    }
    cnt = (uint64_t)(*numfids - n) < pos ? *numfids - n : pos;
    if (cnt) {
        pos = 0;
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
            a->value = cnt;
            a->len = 8;
            a->data = &a->value;
        }
        {
            struct sql_arg *a = &args[2];

            a->idx = 3;
            a->type = 1;
            a->value = pos;
            a->len = 8;
            a->data = &a->value;
        }
        if (t->random)
            rc = sql_exec(db, 136, "SELECT fid   FROM trksessionview  WHERE trksessionid=?1  ORDER BY randomid  LIMIT ?2 OFFSET ?3;", args, 3, &res);
        else
            rc = sql_exec(db, 135, "SELECT fid   FROM trksessionview  WHERE trksessionid=?1  ORDER BY sequentialid  LIMIT ?2 OFFSET ?3;", args, 3, &res);
        if (rc == -1 || res == NULL) {
            pthread_rwlock_unlock(&trk_rwlock);
            MME_LOG(2, "trk_getfid", 1535, 0, "Error selecting next track(s)");
            *numfids = n;
            return 0;
        }
        m = qdb_rows(res);
        if (m <= 0) {
            pthread_rwlock_unlock(&trk_rwlock);
            *numfids = n;
            MME_LOG(2, "trk_getfid", 1544, 0, "Error.  No rows when getting next track(s).");
            qdb_freeresult(res);
            return 0;
        }
        for (i = 0; i < m; i++)
            (fids + n)[i] = *(uint64_t *)qdb_cell(res, i, 0);
        qdb_freeresult(res);
    } else
        m = 0;
    pthread_rwlock_unlock(&trk_rwlock);
    if (*numfids == n + m)
        return 0;
    for (i = 0; i + n + m < *numfids; i++)
        (fids + n + m)[i] = fids[(n + m + i) % t->total];
    return 0;
}

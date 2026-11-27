#include "trk.h"

int trkview_clear(void *db, uint64_t sid) __asm__("FUN_081a6cc0");
int trk_entry_cmp(const void *a, const void *b) __asm__("FUN_081a6e00");
int qdb_cell_length(void *res, int row, int col);

struct trk_session *trk_load(void **db, uint64_t ccid, uint64_t sid, char reload)
{
    struct sql_arg args[1];
    struct trk_session s;
    void *res;
    void *cres;
    void *fres;
    struct trk_entry *table;
    struct trk_session *t;
    struct trk_session *c;
    int stale;
    char *err;
    int count;
    int i;

    res = NULL;
    cres = NULL;
    fres = NULL;
    table = NULL;
    memset(args, 0, sizeof args);
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = sid;
    args[0].len = 8;
    args[0].data = &args[0].value;
    if (sql_exec(db, 134, "SELECT track_offset, saved_offset, savedposition, mode, random,        repeat, tvcomplete, statement,        (SELECT trksessionid from trksessionview where trksessionid=?1 LIMIT 1)   FROM trksessions  WHERE trksessionid=?1;", args, 1, &res) == -1)
        return NULL;
    if (qdb_rows(res) != 1) {
        MME_LOG(1, "trkview_load", 179, 0, "Couldn't load trksessionid %llu, found %d rows", sid, qdb_rows(res));
        qdb_freeresult(res);
        errno = ENODATA;
        return NULL;
    }
    memset(&s, 0, sizeof s);
    s.sid = sid;
    s.offset = *(uint64_t *)qdb_cell(res, 0, 0);
    s.saved_fid = *(uint64_t *)qdb_cell(res, 0, 1);
    s.save_size = qdb_cell_length(res, 0, 2);
    if (s.save_size == -1) {
        if (verbose > 0)
            MME_LOG(3, "trkview_load", 193, 1, "Unable to get length of saved position for track session with ID %llu: %s (%d).", sid, strerror(errno), errno);
        s.save_data = NULL;
    } else {
        s.save_data = malloc(s.save_size);
        if (s.save_data == NULL) {
            if (verbose > 0)
                MME_LOG(3, "trkview_load", 202, 1, "Unable to allocate %d bytes for saved position for track session with ID %llu: %s (%d).", s.save_size, sid, strerror(errno), errno);
            s.save_size = 0;
        } else {
            memcpy(s.save_data, qdb_cell(res, 0, 2), s.save_size);
        }
    }
    s.mode = *(int *)qdb_cell(res, 0, 3);
    s.random = *(int *)qdb_cell(res, 0, 4);
    s.repeat = *(int *)qdb_cell(res, 0, 5);
    s.tvcomplete = *(int *)qdb_cell(res, 0, 6);
    s.statement = qdb_cell(res, 0, 7);
    s.res = res;
    s.ccid = ccid;
    pthread_rwlock_rdlock(&trk_rwlock);
    c = trk_find(sid);
    if (c) {
        s.offset = c->offset;
        s.repeat = c->repeat;
        s.random = c->random;
    }
    pthread_rwlock_unlock(&trk_rwlock);
    stale = qdb_cell(res, 0, 8) != NULL;
    if (s.tvcomplete == 0 || reload == 1)
        s.flush = trksessionview_autowrite;
    if (stale && s.tvcomplete == 0 && reload == 0) {
        MME_LOG(2, "trkview_load", 243, 0, "Found stale entries in trksessionview for trksessionid %llu", sid);
        trkview_clear(db, sid);
    }
    if (s.tvcomplete == 0 || reload != 0) {
        if (qdb_statement(*db, "SELECT distinct(%s) FROM (%s) WHERE %s != 0;", s.mode == 0 ? "fid" : "bid", s.statement, s.mode == 0 ? "fid" : "bid") == -1) {
            err = qdb_geterrmsg(*db);
            MME_LOG(171, "trkview_load", 262, 0, "Could not read trksession fids for trksessionid %llu (qdb error: %s)", sid, err ? err : "null");
            qdb_freeresult(res);
            return NULL;
        }
        fres = qdb_getresult(*db);
        if (fres == NULL) {
            err = qdb_geterrmsg(*db);
            MME_LOG(171, "trkview_load", 270, 0, "Could not read trksession fids for trksessionid %llu (qdb error: %s)", sid, err ? err : "null");
            qdb_freeresult(res);
            return NULL;
        }
        table = malloc(qdb_rows(fres) * sizeof *table);
        if (table == NULL) {
            MME_LOG(2, "trkview_load", 278, 0, "Couldn't allocate memory for random array, size %d!", qdb_rows(fres));
            qdb_freeresult(res);
            qdb_freeresult(fres);
            return NULL;
        }
        count = qdb_rows(fres);
        for (i = 0; i < count; i++) {
            table[i].fid = i;
            table[i].rpos = rand();
        }
        qsort(table, count, sizeof *table, trk_entry_cmp);
        for (i = 0; i < count; i++) {
            table[i].rpos = table[i].fid;
            table[i].fid = *(uint64_t *)qdb_cell(fres, i, 0);
            table[table[i].rpos].ridx = i;
        }
        qdb_freeresult(fres);
        fres = NULL;
    } else {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = sid;
        args[0].len = 8;
        args[0].data = &args[0].value;
        if (sql_exec(db, 141, "SELECT count(fid)   FROM trksessionview  WHERE trksessionid=?1;", args, 1, &cres) == -1) {
            qdb_freeresult(res);
            return NULL;
        }
        if (qdb_rows(cres) == 1 && qdb_cell(cres, 0, 0) != NULL) {
            count = *(int *)qdb_cell(cres, 0, 0);
        } else {
            qdb_freeresult(res);
            qdb_freeresult(cres);
            return NULL;
        }
    }
    t = calloc(1, sizeof *t);
    if (t) {
        *t = s;
        t->table = table;
        t->total = count;
    } else {
        free(table);
        qdb_freeresult(res);
        qdb_freeresult(fres);
        MME_LOG(2, "trkview_load", 353, 0, "Could not allocate memory for new trkcache node");
        return NULL;
    }
    return t;
}

#include "trk.h"

int trkview_clear(void *db, uint64_t sid) __asm__("FUN_081a6cc0");
int trk_entry_cmp(const void *a, const void *b) __asm__("FUN_081a6e00");

struct trk_session *trk_find(uint64_t sid)
{
    struct trk_session *t;

    for (t = LIST_FIRST(&trk_sessions); t; t = LIST_NEXT(t, link))
        if (t->sid == sid)
            return t;
    errno = ESRCH;
    return NULL;
}

struct trk_session *trk_findcc(uint64_t ccid)
{
    struct trk_session *t;

    for (t = LIST_FIRST(&trk_sessions); t; t = LIST_NEXT(t, link))
        if (t->ccid == ccid)
            return t;
    errno = ESRCH;
    return NULL;
}

int trkview_clear(void *db, uint64_t sid)
{
    struct sql_arg args[1];
    int rc;

    rc = sql_lock(db, 3);
    if (rc >= 0) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = sid;
        args[0].len = 8;
        args[0].data = &args[0].value;
        rc = sql_exec(db, 130, "DELETE   FROM trksessionview  WHERE (trksessionid NOT IN \t\t(SELECT trksessionid FROM controlcontexts))     OR trksessionid=?1;", args, 1, NULL);
    }
    if (rc >= 0) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = sid;
        args[0].len = 8;
        args[0].data = &args[0].value;
        rc = sql_exec(db, 147, "UPDATE trksessions   SET  tvcomplete=0  WHERE (trksessionid NOT IN \t\t(SELECT trksessionid FROM controlcontexts))     OR trksessionid=?1;", args, 1, NULL);
    }
    if (rc >= 0)
        rc = sql_commit(db);
    else
        sql_rollback(db);
    return rc;
}

void trk_free(struct trk_session *t)
{
    free(t->table);
    qdb_freeresult(t->res);
    free(t->save_data);
    free(t);
}

int trk_entry_cmp(const void *a, const void *b)
{
    return ((const struct trk_entry *)a)->rpos - ((const struct trk_entry *)b)->rpos;
}

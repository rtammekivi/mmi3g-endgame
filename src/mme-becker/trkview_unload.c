#include "trk.h"

int trkview_clear(void *db, uint64_t sid) __asm__("FUN_081a6cc0");

int trk_unload(void *db, uint64_t sid)
{
    struct trk_session *t;
    struct sql_arg args[2];
    uint64_t ccid;

    if (sid != 0) {
        pthread_rwlock_wrlock(&trk_rwlock);
        t = trk_find(sid);
        if (t)
            LIST_REMOVE(t, link);
        pthread_rwlock_unlock(&trk_rwlock);
        if (t) {
            ccid = t->ccid;
            trk_free(t);
            ntfy_add_event(ccid, 1, 0x2c, &sid, 8);
        }
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = 0;
        args[0].len = 8;
        args[0].data = &args[0].value;
        {
            struct sql_arg *a = &args[1];

            a->idx = 2;
            a->type = 1;
            a->value = sid;
            a->len = 8;
            a->data = &a->value;
        }
        if (sql_exec(db, 131, "UPDATE trksessions SET tvcomplete=?1 WHERE trksessionid=?2;", args, 2, NULL) == -1) {
            MME_LOG(2, "trkview_unload", 402, 0, "Could not clear tvcomplete from trksessionid %llu", sid);
            return -1;
        }
    }
    if (trkview_clear(db, sid) == -1) {
        MME_LOG(2, "trkview_unload", 410, 0, "Could not delete stale entries from trksssionview");
        return -1;
    }
    return 0;
}

int trk_step(uint64_t total, int64_t delta, int repeat, uint64_t *pos)
{
    int64_t p;

    if (repeat == 1)
        p = *pos;
    else
        p = *pos + delta;
    if (p < 0 || p >= total) {
        if (repeat == 0 || total == 0)
            goto nodata;
        if (p > 0) {
            p = p % total;
        } else {
            p = p % (int64_t)total + total;
            if (p == total)
                p = 0;
        }
    }
    *pos = p;
    return 0;
nodata:
    errno = ENODATA;
    return -1;
}

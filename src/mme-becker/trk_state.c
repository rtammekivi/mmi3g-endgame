#include "trk.h"

int trk_getsavedstate(void *db, uint64_t sid, uint64_t *fid, void **save_data, int *save_data_size)
{
    struct trk_session *t;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || fid == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_getsavedstate", 1964, 0, "Invalid parameter: trksessionid=%llu, fid=%p, save_data=%p, save_data_size=%p", sid, fid, save_data, save_data_size);
        errno = EINVAL;
        return -1;
    }
    if (t->saved_fid == 0) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_getsavedstate", 1973, 0, "Resuming trksessionid (%llu) failed because mme_trksession_save_state() was never called", sid);
        errno = ENODATA;
        return -1;
    }
    if (save_data && save_data_size) {
        *save_data = malloc(t->save_size);
        if (*save_data == NULL) {
            pthread_rwlock_unlock(&trk_rwlock);
            MME_LOG(2, "trk_getsavedstate", 1983, 0, "Cannot return track session state; no memory.");
            errno = ENOMEM;
            return -1;
        }
        memcpy(*save_data, t->save_data, t->save_size);
        *save_data_size = t->save_size;
    }
    *fid = t->saved_fid;
    pthread_rwlock_unlock(&trk_rwlock);
    return 0;
}

int trk_setmsid(void **db, uint64_t sid, uint64_t msid)
{
    struct sql_arg args[2];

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
        a->value = msid;
        a->len = 8;
        a->data = &a->value;
    }
    if (sql_exec(db, 140, "UPDATE mediastores    SET trksessionid=?1  WHERE msid=?2;", args, 2, NULL) == -1) {
        do {
            char *msg = qdb_geterrmsg(*db);

            mme_log(171, "trk_setmsid", 2012, 0, "Error setting mediastore %llu trksession %llu (qdb error: %s)", msid, sid, msg ? msg : (char *)0x08216340);
        } while (0);
    } else {
        if (qdb_rowchanges(*db, NULL) == 1)
            return 0;
        mme_log(2, "trk_setmsid", 2018, 0, "Could not save trksessionid %lld to msid %lld because msid %lld does not exist", sid, msid, msid);
        do {
            errno = EINVAL;
        } while (0);
    }
    return -1;
}

int trk_getabortcount(uint64_t sid, int *count)
{
    struct trk_session *t;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || count == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        errno = EINVAL;
        return -1;
    }
    if (t->repeat == 1)
        *count = t->repeat;
    else
        *count = t->total;
    pthread_rwlock_unlock(&trk_rwlock);
    return 0;
}

int trk_shutdown(void)
{
    return 0;
}

int trk_istvcomplete(uint64_t sid)
{
    struct trk_session *t;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t->tvcomplete) {
        pthread_rwlock_unlock(&trk_rwlock);
        return 1;
    }
    pthread_rwlock_unlock(&trk_rwlock);
    return 0;
}

int trk_flush(uint64_t sid)
{
    struct trk_session *t;

    pthread_rwlock_wrlock(&trk_rwlock);
    t = trk_find(sid);
    if (t) {
        if (t->done != t->total) {
            t->flush = 1;
            pthread_cond_signal(&trk_cond);
        } else {
            ntfy_add_event(t->ccid, 1, 43, &sid, 8);
        }
        pthread_rwlock_unlock(&trk_rwlock);
        return 0;
    } else {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_flush", 2109, 0, "Cannot flush trksessionid %llu, not loaded", sid);
        errno = EINVAL;
        return -1;
    }
}

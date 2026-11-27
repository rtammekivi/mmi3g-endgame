#include "trk.h"

int trk_reload(void *db, uint64_t sid)
{
    struct trk_session *c;
    struct trk_session *t;
    uint64_t ccid;

    pthread_rwlock_wrlock(&trk_rwlock);
    c = trk_find(sid);
    if (c == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_reload", 909, 0, "Tried to reload an trksessionid (%llu) that wasn't loaded", sid);
        errno = EINVAL;
        return -1;
    }
    ccid = c->ccid;
    pthread_rwlock_unlock(&trk_rwlock);
    t = trk_load(db, ccid, sid, 1);
    if (t == NULL)
        return -1;
    trk_unload(db, sid);
    pthread_rwlock_wrlock(&trk_rwlock);
    LIST_INSERT_HEAD(&trk_sessions, t, link);
    pthread_rwlock_unlock(&trk_rwlock);
    pthread_cond_signal(&trk_cond);
    if (!trksessionview_autowrite)
        ntfy_add_event(ccid, 1, 0x2b, &sid, 8);
    return 0;
}

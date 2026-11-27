#include "trk.h"

int trk_getoffset(uint64_t sid, int dir, uint64_t *offset)
{
    struct trk_session *t;
    uint64_t pos;
    int rc;

    pthread_rwlock_rdlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || offset == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_getoffset", 752, 0, "Called with invalid parameter trksessionid = %llu, offset = %p", sid, offset);
        errno = EINVAL;
        return -1;
    }
    pos = t->offset;
    rc = trk_step(t->total, dir, t->repeat, &pos);
    pthread_rwlock_unlock(&trk_rwlock);
    if (rc == -1) {
        if (verbose > 0)
            MME_LOG(5, "trk_getoffset", 763, 1, "No more tracks to play.");
        return -1;
    }
    *offset = pos;
    return 0;
}

#include "trk.h"

int trk_saveoffset(uint64_t sid, uint64_t offset)
{
    struct trk_req *req;
    struct trk_session *t;

    req = calloc(1, sizeof *req);
    if (req == NULL) {
        MME_LOG(1, "trk_saveoffset", 1813, 0, "Could not allocate memory: %s", strerror(errno));
        return -1;
    }
    req->type = 4;
    req->sid = sid;
    req->arg = offset;
    pthread_rwlock_wrlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        free(req);
        MME_LOG(2, "trk_saveoffset", 1826, 0, (const char *)0x082173ac, sid);
        errno = EINVAL;
        return -1;
    }
    t->offset = offset;
    pthread_rwlock_unlock(&trk_rwlock);
    pthread_mutex_lock(&trk_mutex);
    TAILQ_INSERT_TAIL(&trk_reqs, req, link);
    pthread_mutex_unlock(&trk_mutex);
    pthread_cond_signal(&trk_cond);
    return 0;
}

int trk_setrandom(void *db, uint64_t ccid, uint64_t sid, int random, uint64_t fid)
{
    struct trk_req *req;
    struct trk_session *t;
    uint64_t offset;
    int rc = 0;

    req = calloc(1, sizeof *req);
    if (req == NULL) {
        MME_LOG(1, "trk_setrandom", 1856, 0, "Could not allocate memory: %s", strerror(errno));
        return -1;
    }
    req->type = 2;
    req->sid = sid;
    req->arg = (unsigned)random;
    pthread_rwlock_wrlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || t->ccid != ccid) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_setrandom", 1870, 0, "Invalid parameter: trksessionid=%llu, ccid=%llu", sid, ccid);
        free(req);
        errno = EINVAL;
        return -1;
    }
    if (t->random == random) {
        pthread_rwlock_unlock(&trk_rwlock);
        return 0;
    }
    t->random = random;
    pthread_rwlock_unlock(&trk_rwlock);
    pthread_mutex_lock(&trk_mutex);
    TAILQ_INSERT_TAIL(&trk_reqs, req, link);
    pthread_mutex_unlock(&trk_mutex);
    pthread_cond_signal(&trk_cond);
    if (fid != 0) {
        rc = trk_findoffset(db, sid, fid, &offset);
        if (rc != -1)
            rc = trk_saveoffset(sid, offset);
    }
    return rc;
}

int trk_setrepeat(uint64_t ccid, uint64_t sid, int repeat)
{
    struct trk_req *req;
    struct trk_session *t;

    req = calloc(1, sizeof *req);
    if (req == NULL) {
        MME_LOG(1, "trk_setrepeat", 1915, 0, "Could not allocate memory: %s", strerror(errno));
        return -1;
    }
    req->type = 3;
    req->sid = sid;
    req->arg = (unsigned)repeat;
    pthread_rwlock_wrlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || t->ccid != ccid) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_setrepeat", 1929, 0, "Invalid parameter: trksessionid=%llu, repeat=%d", sid, repeat);
        free(req);
        errno = EINVAL;
        return -1;
    }
    if (t->repeat == repeat) {
        pthread_rwlock_unlock(&trk_rwlock);
        return 0;
    }
    t->repeat = repeat;
    pthread_rwlock_unlock(&trk_rwlock);
    pthread_mutex_lock(&trk_mutex);
    TAILQ_INSERT_TAIL(&trk_reqs, req, link);
    pthread_mutex_unlock(&trk_mutex);
    pthread_cond_signal(&trk_cond);
    return 0;
}

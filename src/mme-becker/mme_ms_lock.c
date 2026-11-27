#include "mmeint.h"
#include <pthread.h>
#include <time.h>

struct ms_lock {
    uint64_t msid;
    int type;
    int pad;
};

struct cancel_entry {
    int type;
    int (*func)(uint64_t msid);
};

int sync_cancel_all(uint64_t msid);
int mediacopier_cancel(int a);
int mme_ms_concurrency_limit_get(uint64_t msid);

extern struct ms_lock ms_locks[32] __asm__("d_08233318");

int sync_type_cancel(uint64_t msid)
{
    return sync_cancel_all(msid);
}

int copy_type_cancel(uint64_t msid)
{
    mediacopier_cancel(0);
    return 0;
}

static int wait_timeout = 20;
static pthread_mutex_t lock_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t table_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t unlock_cond = PTHREAD_COND_INITIALIZER;
static char wait_cancelled = 0;
static struct cancel_entry cancel_funcs[] = {
    { 1, copy_type_cancel },
    { 3, sync_type_cancel },
    { -1, NULL },
};
static unsigned ms_lock_count = 0;

int (*cancel_func_get(int type))(uint64_t)
{
    int i;

    for (i = 0; cancel_funcs[i].func != NULL; i++) {
        if (cancel_funcs[i].type == type)
            return cancel_funcs[i].func;
    }
    return NULL;
}

const char *mme_ms_lock_type_to_str(int type)
{
    const char *s;

    s = "<invalid type>";
    switch (type) {
    case -1:
        s = "<error>";
        break;
    case 0:
        s = "available";
        break;
    case 1:
        s = "copy";
        break;
    case 2:
        s = "playback";
        break;
    case 3:
        s = "sync";
        break;
    }
    return s;
}

static int should_release_lock(int type, int held)
{
    if (type == held) {
        if (verbose > 0)
            MME_LOG(3, "should_release_lock", 203, 1, "media store already held by %s.", mme_ms_lock_type_to_str(type));
        return 0;
    }
    if (type == 2)
        return 1;
    return 0;
}

int mme_ms_locking_init(void)
{
    memset(ms_locks, 0, sizeof ms_locks);
    ms_lock_count = 0;
    return 0;
}

static int ms_lock_add(uint64_t msid, int type)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (ms_locks[i].msid == 0) {
            ms_locks[i].msid = msid;
            ms_locks[i].type = type;
            ms_lock_count++;
            return 0;
        }
    }
    return -1;
}

static int ms_lock_find(uint64_t msid, int *type)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (ms_locks[i].msid == msid) {
            *type = ms_locks[i].type;
            return 1;
        }
    }
    return 0;
}

static int ms_lock_held(uint64_t msid)
{
    int i;
    unsigned n;

    for (i = 0, n = 0; i < 32 && n < ms_lock_count; i++) {
        if (ms_locks[i].msid != 0) {
            n++;
            if (ms_locks[i].msid == msid)
                return 1;
        }
    }
    return 0;
}

static int ms_lock_remove(uint64_t msid, int type)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (ms_locks[i].msid == msid) {
            ms_locks[i].msid = 0;
            ms_lock_count--;
            return 0;
        }
    }
    return -1;
}

static int wait_unlock(uint64_t msid, int type)
{
    struct timespec ts;
    int held;
    int rc;

    pthread_mutex_lock(&table_mutex);
    memset(&ts, 0, sizeof ts);
    ts.tv_sec = time(NULL) + wait_timeout;
    ts.tv_nsec = 0;
    held = ms_lock_held(msid);
    if (held == -1)
        return held;
    if (held != 0) do {
        wait_cancelled = 1;
        do {
            rc = pthread_cond_timedwait(&unlock_cond, &table_mutex, &ts);
            if (rc != 0) {
                MME_LOG(2, "wait_cancelled", 365, 0, "Error waiting for unlock on media store %llu: %s (%d).", msid, strerror(rc), rc);
                errno = rc;
                return -1;
            }
        } while (wait_cancelled);
        held = ms_lock_held(msid);
        if (held == -1)
            return held;
    } while (held != 0);
    return 0;
}

int mme_ms_lock(uint64_t msid, int type)
{
    int held;
    int unlock;
    int rc;
    int (*cancel)(uint64_t);

    held = rc = -1;
    unlock = 1;
    if (verbose > 3)
        MME_LOG(5, "mme_ms_lock", 393, 4, "Lock call for media store %llu of type %s.", msid, mme_ms_lock_type_to_str(type));
    rc = mme_ms_concurrency_limit_get(msid);
    switch (rc) {
    case -1:
        MME_LOG(2, "mme_ms_lock", 403, 0, "Unable to get concurrency limit for media store with ID %llu.", msid);
        return -1;
    case 0:
        return 0;
    case 1:
        break;
    default:
        MME_LOG(2, "mme_ms_lock", 420, 0, "Media store with ID %llu has unsupported concurrency limit of %d.", msid, rc);
        return -1;
    }
    pthread_mutex_lock(&lock_mutex);
    while ((pthread_mutex_lock(&table_mutex), rc = ms_lock_find(msid, &held)) != -1) {
        if (rc == 0) {
            if (ms_lock_add(msid, type) == 0)
                held = 0;
            break;
        }
        if (verbose > 3)
            MME_LOG(5, "mme_ms_lock", 461, 4, "Media store already locked for %s.", mme_ms_lock_type_to_str(held));
        if (should_release_lock(type, held)) {
            if (verbose > 3)
                MME_LOG(5, "mme_ms_lock", 466, 4, "Attempting to release held lock.");
            unlock = 0;
            pthread_mutex_unlock(&table_mutex);
            cancel = cancel_func_get(held);
            if (cancel != NULL && cancel(msid) == 0) {
                unlock = 1;
                if (wait_unlock(msid, held) == -1)
                    MME_LOG(2, "mme_ms_lock", 484, 0, "Failed to remove lock by %s from media store %llu.", mme_ms_lock_type_to_str(held), msid);
                else if (ms_lock_add(msid, type) != -1)
                    held = 0;
            }
        }
        break;
    }
out:
    if (unlock)
        pthread_mutex_unlock(&table_mutex);
    pthread_mutex_unlock(&lock_mutex);
    return held;
}

int mme_ms_unlock(uint64_t msid, int type)
{
    int rc;

    if (verbose > 3)
        MME_LOG(5, "mme_ms_unlock", 515, 4, "Unlock call for media store %llu of type %s.", msid, mme_ms_lock_type_to_str(type));
    pthread_mutex_lock(&table_mutex);
    if (ms_lock_remove(msid, type) == -1) {
        pthread_mutex_unlock(&table_mutex);
        return 0;
    }
    if (wait_cancelled) {
        wait_cancelled = 0;
        rc = pthread_cond_signal(&unlock_cond);
        if (rc != 0) {
            MME_LOG(2, "mme_ms_unlock", 544, 0, "Error signalling unlock of media store %llu: %s (%d).", msid, strerror(rc), rc);
            pthread_mutex_unlock(&table_mutex);
            errno = rc;
            return -1;
        }
    }
    pthread_mutex_unlock(&table_mutex);
    return 0;
}

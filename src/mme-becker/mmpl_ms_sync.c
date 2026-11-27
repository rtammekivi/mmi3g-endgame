#include "sync.h"
#include <sched.h>

int mmpl_connect(void *db, const char *name);
void mmpl_disconnect(void *db);
void mmpl_ms_sync_thread(struct sync_thread *t, void *db);
struct sync_thread *pending_sync_next_get(void);
struct sync_thread *sync_context_create(uint64_t msid, const char *mountpath, const char *folder, int id, int flag, const char *file, uint64_t fid);
void sync_context_release(struct sync_thread *t);

extern const char *mmedb;
extern int sync_prio;

struct sync_fail_event {
    uint64_t msid;
    int id;
};

void *mmpl_ms_sync_thread_loop(void *arg)
{
    struct sync_thread *t;
    char db[1416];
    struct sync_fail_event ev;

    t = arg;
    if (mmpl_connect(db, mmedb) == -1) {
        MME_LOG(1, "mmpl_ms_sync_thread_loop", 1781, 0, "Unable to connect to database for synchronization of %llu '%s'.", t->msid, t->mountpath);
        ev.msid = t->msid;
        ev.id = t->status;
        ntfy_add_event(0, 2, 29, &ev, sizeof(ev));
        return NULL;
    }
    for (;;) {
        mmpl_ms_sync_thread(t, db);
        t = pending_sync_next_get();
        if (t == NULL)
            break;
        if (verbose > 4)
            mme_log(5, "mmpl_ms_sync_thread_loop", 1807, 5, "Sync thread id %d now syncing '%s' (%lld).", t->tid, t->mountpath, t->msid);
    }
    mmpl_disconnect(db);
    return NULL;
}

int mmpl_ms_sync(void *db, uint64_t msid, const char *mountpath, const char *folder, const char *file, int id, int flag, uint64_t fid)
{
    struct sync_fail_event ev;
    pthread_attr_t attr;
    struct sched_param param;
    int policy;
    struct sync_thread *t;
    int rc;

    ev.msid = msid;
    ev.id = id;
    t = sync_context_create(msid, mountpath, folder, id, flag, file, fid);
    if (t == NULL) {
        if (errno != 0) {
            ntfy_add_event(0, 2, 29, &ev, sizeof(ev));
            return -1;
        }
        ntfy_add_event(0, 2, 34, &ev, sizeof(ev));
        return 0;
    }
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (sync_prio != 0) {
        rc = pthread_getschedparam(pthread_self(), &policy, &param);
        if (rc != 0) {
            MME_VLOG(0, 3, "mmpl_ms_sync", 1865, 1, "Error getting scheduling; cannot adjust sync priority: %s (%d).", strerror(rc), rc);
        } else {
            param.sched_priority = sync_prio;
            rc = pthread_attr_setschedparam(&attr, &param);
            if (rc != 0) {
                MME_VLOG(0, 3, "mmpl_ms_sync", 1872, 1, "Error setting sync priority to %d: %s (%d).", sync_prio, strerror(rc), rc);
            } else {
                rc = pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
                if (rc != 0)
                    MME_VLOG(0, 3, "mmpl_ms_sync", 1879, 1, "Error setting sync thread attributes to explicit: %s (%d).", strerror(rc), rc);
            }
        }
    }
    rc = pthread_create(&t->tid, &attr, mmpl_ms_sync_thread_loop, t);
    if (rc != 0) {
        sync_context_release(t);
        ntfy_add_event(0, 2, 29, &ev, sizeof(ev));
        MME_LOG(2, "mmpl_ms_sync", 1891, 0, "Unable to sync msid %lld; could not start thread: %s (%d).", msid, strerror(rc), errno);
        errno = rc;
        return -1;
    }
    if (verbose > 4)
        mme_log(5, "mmpl_ms_sync", 1900, 5, "Started sync thread for '%s' (%lld); thread id %d.", mountpath, msid, t->tid);
    return 0;
}

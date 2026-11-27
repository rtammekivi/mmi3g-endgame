#include "sync.h"

int sync_context_release(struct sync_thread *t)
{
    uint64_t msid;
    unsigned i;
    int released;
    int unallocated;

    released = 0;
    unallocated = 0;
    msid = 0;
    i = pthread_mutex_lock(&sync_context_data.mutex);
    if (i != 0) {
        MME_LOG(1, "sync_context_release", 832, 0, (char *)0x08213630, strerror(i), i);
        return -1;
    }
    for (i = 0; i < sync_context_data.count; i++) {
        if (&sync_context_data.threads[i] == t) {
            if (sync_context_data.threads[i].msid == 0) {
                MME_LOG(1, "sync_context_release", 850, 0, "Attempt to de-allocate unallocated sync thread context at %p.", t);
                unallocated = 1;
                break;
            }
            msid = sync_context_data.threads[i].msid;
            sync_context_data.threads[i].msid = 0;
            sync_context_data.active--;
            released = 1;
            i = pthread_cond_broadcast(&sync_context_data.cond);
            if (i != 0)
                MME_LOG(2, "sync_context_release", 868, 0, "Unable to signal synchronization state change: %s (%d).", strerror(i), i);
            break;
        }
    }
    pthread_mutex_unlock(&sync_context_data.mutex);
    if (!released) {
        if (!unallocated)
            MME_LOG(1, "sync_context_release", 888, 0, "Attempt to de-allocate a non-existent sync thread context %p.", t);
        return -1;
    }
    if (verbose > 3)
        MME_LOG(5, "sync_context_release", 894, 4, "De-allocated context for sync thread for msid %lld at %p.", msid, t);
    return 0;
}

int sync_cancel_all(uint64_t msid);

int sync_terminate(void)
{
    int rc;

    rc = sync_cancel_all(0);
    if (rc == -1)
        return rc;
    rc = pthread_mutex_lock(&sync_context_data.mutex);
    if (rc != 0) {
        MME_LOG(1, "sync_terminate", 917, 0, (char *)0x08213630, strerror(rc), rc);
        errno = rc;
        return -1;
    }
    while (sync_context_data.active != 0) {
        rc = pthread_cond_wait(&sync_context_data.cond, &sync_context_data.mutex);
        if (rc != 0) {
            MME_LOG(2, "sync_terminate", 927, 0, "Unable to wait for sync cancellation: %s (%d).", strerror(rc), rc);
            pthread_mutex_unlock(&sync_context_data.mutex);
            errno = rc;
            return -1;
        }
    }
    pthread_mutex_unlock(&sync_context_data.mutex);
    return 0;
}

int sync_cancel_all(uint64_t msid)
{
    struct {
        uint64_t msid;
        int status;
    } ev;
    struct sync_thread *p;
    unsigned i;

    i = pthread_mutex_lock(&sync_context_data.mutex);
    if (i != 0) {
        MME_LOG(1, "sync_cancel_all", 952, 0, (char *)0x08213630, strerror(i), i);
        errno = i;
        return -1;
    }
    for (i = 0; i < sync_context_data.count; i++)
        if (sync_context_data.threads[i].msid != 0 && (msid == 0 || sync_context_data.threads[i].msid == msid))
            sync_context_data.threads[i].cancelled = 1;
    for (p = sync_context_data.pending; p != NULL; p = p->next) {
        if (msid == 0 || p->msid == msid) {
            ev.msid = msid;
            ev.status = p->status;
            ntfy_add_event(0, 2, 29, &ev, sizeof ev);
            p->msid = 0;
        }
    }
    pthread_mutex_unlock(&sync_context_data.mutex);
    return 0;
}

int sync_cancel_dir(int status)
{
    int rc;

    rc = pthread_mutex_lock(&sync_context_data.mutex);
    if (rc != 0) {
        MME_LOG(1, "sync_cancel_dir", 1007, 0, (char *)0x08213630, strerror(rc), rc);
        errno = rc;
        return -1;
    }
    rc = sync_cancel_by_status(status);
    pthread_mutex_unlock(&sync_context_data.mutex);
    return rc;
}

struct sync_thread *pending_sync_next_get(void)
{
    struct sync_thread *p;
    struct sync_thread *t;
    int rc;

    t = NULL;
    rc = pthread_mutex_lock(&sync_context_data.mutex);
    if (rc != 0) {
        MME_LOG(1, "pending_sync_next_get", 1028, 0, "Error taking sync context data mutex: %s (%d).", strerror(rc), rc);
        return NULL;
    }
    for (p = sync_context_data.pending; p != NULL; p = p->next) {
        if (p->msid != 0) {
            t = sync_active_add(p->msid, p->mountpath, p->folder, p->status, (unsigned short)p->type | p->flags, p->file, p->id);
            if (t == NULL) {
                if (verbose > 5)
                    MME_LOG(5, "pending_sync_next_get", 1047, 6, "Unable to move pending to active list.");
            } else {
                t->cancelled = p->cancelled;
                t->tid = pthread_self();
                p->msid = 0;
            }
            break;
        }
    }
    pthread_mutex_unlock(&sync_context_data.mutex);
    if (verbose > 5)
        MME_LOG(5, "pending_sync_next_get", 1075, 6, "location %p, msid %llu at '%s'.", t, t ? t->msid : 0, t ? t->mountpath : (char *)0x082133c0);
    return t;
}

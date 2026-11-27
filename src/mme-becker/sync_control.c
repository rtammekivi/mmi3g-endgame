#include "sync.h"
#include <pthread.h>

struct sync_control {
    struct sync_control *next;
    int pad4;
    uint64_t msid;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    char running;
    unsigned suspend;
    int refs;
    void *thread;
};

extern pthread_mutex_t sync_controls_mutex __asm__("d_0822bcfc");
extern struct sync_control *sync_controls __asm__("d_0822bd04");

int mme_ms_lock(uint64_t msid, int type);
int mme_ms_unlock(uint64_t msid, int type);
int db_cleanup_suspend(void);
int db_cleanup_resume(void);

static struct sync_control *sync_control_find(uint64_t msid)
{
    struct sync_control *c;
    int rc;

    rc = pthread_mutex_lock(&sync_controls_mutex);
    if (rc != 0) {
        MME_LOG(1, "sync_control_find", 97, 0, "Unable to take synchronization controls mutex: %s (%d).", strerror(rc), rc);
        errno = rc;
        return NULL;
    }
    for (c = sync_controls; c != NULL; c = c->next) {
        if (c->msid == msid) {
            rc = pthread_mutex_lock(&c->mutex);
            if (rc != 0) {
                c = NULL;
                MME_LOG(1, "sync_control_find", 112, 0, "Unable to take sync control mutex for media store %llu: %s (%d).", msid, strerror(rc), rc);
                errno = rc;
            } else {
                c->refs++;
            }
            break;
        }
    }
    pthread_mutex_unlock(&sync_controls_mutex);
    return c;
}

static void sync_control_release(struct sync_control *c)
{
    c->refs--;
    pthread_mutex_unlock(&c->mutex);
}

int sync_thread_starting(struct sync_thread *t, void *thread)
{
    struct sync_control *c;
    struct sync_control *last;
    struct sync_control *p;
    int rc;

    rc = pthread_mutex_lock(&sync_controls_mutex);
    if (rc != 0) {
        MME_LOG(1, "sync_thread_starting", 161, 0, "Unable to take synchronization control mutex: %s (%d).", strerror(rc), rc);
        goto fail;
    }
    c = malloc(sizeof *c);
    if (c == NULL) {
        pthread_mutex_unlock(&sync_controls_mutex);
        MME_LOG(1, "sync_thread_starting", 169, 0, "Unable to allocated sync control object.");
        return -1;
    }
    rc = pthread_mutex_init(&c->mutex, NULL);
    if (rc != 0) {
        pthread_mutex_unlock(&sync_controls_mutex);
        MME_LOG(1, "sync_thread_starting", 180, 0, "Unable to initialize sync control mutex: %s (%d).", strerror(rc), rc);
        goto freec;
    }
    rc = pthread_cond_init(&c->cond, NULL);
    if (rc != 0) {
        pthread_mutex_unlock(&sync_controls_mutex);
        MME_LOG(1, "sync_thread_starting", 189, 0, "Unable to initialize sync control condvar: %s (%d).", strerror(rc), rc);
        pthread_mutex_destroy(&c->mutex);
freec:
        free(c);
fail:
        errno = rc;
        return -1;
    }
    c->next = NULL;
    c->msid = t->msid;
    c->running = 1;
    c->suspend = 0;
    c->refs = 0;
    c->thread = thread;
    last = NULL;
    for (p = sync_controls; p != NULL; p = p->next)
        last = p;
    if (last == NULL)
        sync_controls = c;
    else
        last->next = c;
    pthread_mutex_unlock(&sync_controls_mutex);
    db_cleanup_suspend();
    return 0;
}

static int sync_control_wait_on(struct sync_control *c)
{
    int first;
    int rc;

    first = 1;
    while (c->suspend != 0) {
        if (verbose > 2)
            MME_LOG(5, "sync_control_wait_on", 246, 3, "Sync thread on media store %llu suspended (count %u).", c->msid, c->suspend);
        if (first) {
            if (mme_ms_unlock(c->msid, 3) == -1) {
                MME_LOG(2, "sync_control_wait_on", 256, 0, "Unable to unlock media store %llu before suspension.", c->msid);
                return -1;
            }
            first = 0;
        }
        c->running = 0;
        rc = pthread_cond_signal(&c->cond);
        if (rc != 0) {
            MME_LOG(1, "sync_control_wait_on", 270, 0, "Unable to signal suspender of sync thread on media store %llu: %s (%d).", c->msid, strerror(rc), rc);
            mme_ms_lock(c->msid, 3);
            errno = rc;
            return -1;
        }
        rc = pthread_cond_wait(&c->cond, &c->mutex);
        if (rc != 0) {
            MME_LOG(1, "sync_control_wait_on", 289, 0, "Sync thread on media store %llu unable to wait on condvar: %s (%d).", c->msid, strerror(rc), rc);
            mme_ms_lock(c->msid, 3);
            errno = rc;
            return -1;
        }
    }
    if (!first && mme_ms_lock(c->msid, 3) != 0) {
        if (verbose > 0)
            MME_LOG(5, "sync_control_wait_on", 314, 1, "Sync thread unable to lock media store %llu after resuming from suspension.", c->msid);
        return -1;
    }
    c->running = 1;
    return 0;
}

int sync_thread_ending(struct sync_thread *t)
{
    struct sync_control *c;
    struct sync_control *prev;
    int rc;
    int err;

    prev = NULL;
    rc = pthread_mutex_lock(&sync_controls_mutex);
    if (rc != 0) {
        MME_LOG(1, "sync_thread_ending", 328, 0, "Unable to take synchronization control mutex: %s (%d).", strerror(rc), rc);
        errno = rc;
        return -1;
    }
    for (c = sync_controls; c != NULL; prev = c, c = c->next) {
        if (c->msid == t->msid) {
            err = pthread_mutex_lock(&c->mutex);
            if (err != 0) {
                c = NULL;
                MME_LOG(1, "sync_thread_ending", 341, 0, "Unable to take sync control mutex for media store %llu: %s (%d).", t->msid, strerror(err), err);
                errno = err;
                break;
            }
            if (c->refs != 0) {
                pthread_mutex_unlock(&sync_controls_mutex);
                sync_control_wait_on(c);
                if (c->refs != 0) {
                    MME_LOG(2, "sync_thread_ending", 363, 0, "Unable to delete sync control for sync on media store %llu: still held.", t->msid);
                    return -1;
                }
                rc = pthread_mutex_lock(&sync_controls_mutex);
                if (rc != 0) {
                    MME_LOG(1, "sync_thread_ending", 366, 0, "Unable to take synchronization control mutex: %s (%d).", strerror(rc), rc);
                    errno = rc;
                    return -1;
                }
                prev = NULL;
                for (c = sync_controls; c != NULL; prev = c, c = c->next)
                    if (c->msid == t->msid)
                        break;
            }
            if (prev == NULL)
                sync_controls = c->next;
            else
                prev->next = c->next;
            db_cleanup_resume();
            break;
        }
    }
    pthread_mutex_unlock(&sync_controls_mutex);
    if (c == NULL) {
        MME_LOG(2, "sync_thread_ending", 410, 0, "Unable to delete sync control for sync on media store %llu: not found.", t->msid);
        return -1;
    }
    pthread_cond_destroy(&c->cond);
    pthread_mutex_destroy(&c->mutex);
    free(c);
    return 0;
}

int sync_thread_is_cancelled(void *thread)
{
    struct sync_thread *t = thread;
    struct sync_control *c;

    if (t->cancelled == 0) {
        c = sync_control_find(t->msid);
        if (c == NULL) {
            MME_LOG(2, "sync_thread_is_cancelled", 436, 0, "No control found for sync on media store %llu.", t->msid);
        } else {
            if (sync_control_wait_on(c) != -1) {
                sync_control_release(c);
                return t->cancelled;
            }
            sync_control_release(c);
        }
    }
    return 1;
}

int sync_suspend_on_ms(uint64_t msid, char wait)
{
    struct sync_control *c;
    int rc;

    c = sync_control_find(msid);
    if (c != NULL) {
        if (c->running) {
            c->suspend++;
            rc = pthread_cond_signal(&c->cond);
            if (rc != 0) {
                MME_LOG(1, "sync_suspend_on_ms", 477, 0, "Unable to signal sync thread on media store %llu: %s (%d).", msid, strerror(rc), rc);
                sync_control_release(c);
                errno = rc;
                return -1;
            }
            if (verbose > 2)
                MME_LOG(5, "sync_suspend_on_ms", 485, 3, "Sent suspend request to sync thread on media store %llu (count now %u).", msid, c->suspend);
            if (wait) {
                if (verbose > 2)
                    MME_LOG(5, "sync_suspend_on_ms", 494, 3, "Waiting for suspension of sync thread on media store %llu.", msid);
                while (c->running) {
                    rc = pthread_cond_wait(&c->cond, &c->mutex);
                    if (rc != 0) {
                        MME_LOG(1, "sync_suspend_on_ms", 501, 0, "Suspender of sync thread on media store %llu unable to wait on condvar: %s (%d).", msid, strerror(rc), rc);
                        sync_control_release(c);
                        errno = rc;
                        return -1;
                    }
                }
                if (verbose > 2)
                    MME_LOG(5, "sync_suspend_on_ms", 508, 3, "Sync thread on media store %llu reported suspended.", msid);
            }
        }
        sync_control_release(c);
    }
    db_cleanup_suspend();
    return 0;
}

int sync_resume_on_ms(uint64_t msid)
{
    struct sync_control *c;
    int rc;

    c = sync_control_find(msid);
    if (c != NULL) {
        if (c->suspend != 0) {
            c->suspend--;
            rc = pthread_cond_signal(&c->cond);
            if (rc != 0) {
                MME_LOG(1, "sync_resume_on_ms", 562, 0, "Unable to signal sync thread on media store %llu: %s (%d).", msid, strerror(rc), rc);
                sync_control_release(c);
                errno = rc;
                return -1;
            }
            if (verbose > 2)
                MME_LOG(5, "sync_resume_on_ms", 568, 3, "Sent resume request to sync thread on media store %llu (count now %u).", msid, c->suspend);
        }
        sync_control_release(c);
    }
    db_cleanup_resume();
    return 0;
}

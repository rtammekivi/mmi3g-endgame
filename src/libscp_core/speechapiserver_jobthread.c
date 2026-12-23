#include "scp.h"

typedef struct SpChannel {
    int a0;
    struct SpChannel *next;
    void *id;
} SpChannel;

typedef struct SpJob {
    int kind;
    void *id;
    struct SpJob *next;
} SpJob;

typedef struct SpData {
    int a0;
    int a4;
    SpChannel *channels;
    StarRec_PAL_Mutex chanMutex;
    int a16[2];
    void *router;
    int a28[3];
    int active;
    StarRec_PAL_Sema sema;
    StarRec_PAL_Mutex jobMutex;
    SpJob *jobs;
    int stop;
} SpData;

typedef struct SpServer {
    int a0[4];
    SpData *data;
} SpServer;

int GCFRouter_RemoveChannel(void *router, void *channel);
void sSpeechApiServer_FreeChannel(void *item) __asm__("FUN_00038fec");
void sFree_IfEmpty(SpData *d, SpJob *p) __asm__("FUN_000376b8");
void *sSpeechApiServer_JobThread(SpServer *server) __asm__("FUN_00037818");

static __inline__ SpJob *sSpeechApiServer_PopJob(SpData *d)
{
    SpJob *last = NULL;
    SpJob *prev;
    SpJob *cur;

    if (d == NULL || d->jobMutex == NULL) {
        return NULL;
    }
    if (StarRec_PAL_MutexWait(d->jobMutex) != 0) {
        return NULL;
    }
    if (d->jobs != NULL) {
        last = prev = cur = d->jobs;
        while (cur != NULL) {
            prev = last;
            last = cur;
            cur = cur->next;
        }
        if (prev != d->jobs) {
            prev->next = cur;
        } else {
            d->jobs = cur;
        }
    }
    StarRec_PAL_MutexSignal(d->jobMutex);
    return last;
}

static __inline__ void sSpeechApiServer_RemoveChannel(SpData *d, SpJob *job)
{
    int found = 0;
    void *id = job->id;
    SpChannel *n = NULL;
    SpChannel *prev;

    if (d != NULL && d->chanMutex != NULL) {
        StarRec_PAL_MutexWait(d->chanMutex);
        if (d->channels != NULL) {
            n = prev = d->channels;
            do {
                if (n->id == id) {
                    if (prev == n) {
                        d->channels = d->channels->next;
                    } else {
                        prev->next = n->next;
                    }
                    found = 1;
                } else {
                    prev = n;
                    n = n->next;
                }
            } while ((found == 0) & (n != NULL));
        }
        StarRec_PAL_MutexSignal(d->chanMutex);
        if (found == 1 && n != NULL) {
            GCFRouter_RemoveChannel(d->router, n->id);
            sSpeechApiServer_FreeChannel(&n->id);
            internStarRec_PAL_free(n);
        }
    }
}

void *sSpeechApiServer_JobThread(SpServer *server)
{
    SpData *d;
    SpJob *job;

    if (server == NULL) {
        return NULL;
    }
    d = server->data;
    if (d == NULL || d->sema == NULL) {
        return NULL;
    }
    while (d->stop != 1) {
        if (StarRec_PAL_SemaWait(d->sema) != 0) {
            break;
        }
        if (d->active != 1) {
            continue;
        }
        job = sSpeechApiServer_PopJob(d);
        if (job == NULL) {
            continue;
        }
        if (job->kind != 0) {
            continue;
        }
        sSpeechApiServer_RemoveChannel(d, job);
        sFree_IfEmpty(d, job);
    }
    return NULL;
}

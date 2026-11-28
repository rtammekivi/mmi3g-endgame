#include "hwg.h"

typedef struct HGThread {
    int tid;
    int error;
} HGThread;

typedef struct HGCond {
    int cond[2];
    int mutex[2];
} HGCond;

typedef struct HWGLoadBatch {
    void *ctx;
    int unk04;
    int refs;
    int unk0c;
    int count;
    int unk14[2];
    struct HWGLoadBatch *next;
    struct {
        int state;
        void *object;
        char *name;
        HGError *error;
    } *entries;
} HWGLoadBatch;

typedef struct HWGLoadQueue {
    void *ctx;
    int unk04;
    HGThread thread;
    HGCond cond;
    int unk20;
    HWGLoadBatch *pending;
    HWGLoadBatch *active;
    int quit;
} HWGLoadQueue;

extern int hgThreadCreate(HGThread *t, void *(*fn)(void *), void *arg);
extern void hgThreadJoin(HGThread *t);
extern int hgCondCreate(HGCond *c);
extern void hgCondFree(HGCond *c);
extern int hgCondLock(HGCond *c);
extern int hgCondUnlock(HGCond *c);
extern int hgCondWaitLocked(HGCond *c);
extern int hgCondNotify(HGCond *c);
extern int hgCondNotifyAll(HGCond *c);
extern HWGLoadBatch *HWGLoadQueueBatch_create(void *ctx, HGCond *cond, int count);
extern void HWGLoadQueueBatch_release(HWGLoadBatch *l);
extern void HWGLoadQueueBatch_setDone(HWGLoadBatch *l);
extern int HWGLoadQueueBatch_isAllCompleted(HWGLoadBatch *l);
extern void HWGLoadQueueBatch_complete(HWGLoadBatch *l, int i, HGError *err);
extern void HWGLoadQueueBatch_append(HWGLoadBatch **head, HWGLoadBatch *l);
extern int HWGLoadQueueBatch_remove(HWGLoadBatch **head, HWGLoadBatch *l);

void *hwgLoadQueueContext(HWGLoadQueue *q);
void HWGLoadQueue_destroy(HWGLoadQueue *q);
void *HWGLoadQueue_run(void *arg);

static __inline__ void hwgLoadBatchDispose(HWGLoadBatch *b)
{
    void *ctx = b->ctx;

    if (b->refs != 0)
        hgError(ctx, 6, "Resource still referenced");
    else
        hgObjectAbort(b);
}

HWGLoadQueue *HWGLoadQueue_create(void *ctx)
{
    HWGLoadQueue *q = hgAlloc(ctx, sizeof(HWGLoadQueue), 0, 0, 0);
    HGCond *c;
    HGThread *t;

    if (q == 0)
        return 0;
    q->pending = 0;
    q->active = 0;
    q->quit = 0;
    c = &q->cond;
    hgCondCreate(c);
    t = &q->thread;
    hgThreadCreate(t, HWGLoadQueue_run, q);
    if (hgObjectCreate(q, 3, 9, (void (*)(void *))HWGLoadQueue_destroy, ctx))
        return q;
    q->quit = 1;
    hgCondNotifyAll(c);
    hgThreadJoin(t);
    hgFree(ctx, q);
    return 0;
}

void HWGLoadQueue_destroy(HWGLoadQueue *q)
{
    HWGLoadBatch *b;

    q->quit = 1;
    hgCondLock(&q->cond);
    hgCondNotifyAll(&q->cond);
    hgCondUnlock(&q->cond);
    hgThreadJoin(&q->thread);
    for (b = q->pending; b != 0; b = b->next)
        hwgLoadBatchDispose(b);
    for (b = q->active; b != 0; b = b->next)
        hwgLoadBatchDispose(b);
    hgCondFree(&q->cond);
    hgObjectDone(q);
    hgFree(hwgLoadQueueContext(q), q);
}

HWGLoadBatch *HWGLoadQueue_createBatch(HWGLoadQueue *q, int count)
{
    return HWGLoadQueueBatch_create(hwgLoadQueueContext(q), &q->cond, count);
}

void HWGLoadQueue_destroyBatch(HWGLoadQueue *q, HWGLoadBatch *b)
{
    hgCondLock(&q->cond);
    while (!HWGLoadQueueBatch_isAllCompleted(b))
        hgCondWaitLocked(&q->cond);
    HWGLoadQueueBatch_remove(&q->active, b);
    hgCondUnlock(&q->cond);
    HWGLoadQueueBatch_release(b);
    hwgLoadBatchDispose(b);
}

void HWGLoadQueue_enqueueBatch(HWGLoadQueue *q, HWGLoadBatch *b)
{
    hgCondLock(&q->cond);
    HWGLoadQueueBatch_append(&q->pending, b);
    hgCondNotify(&q->cond);
    hgCondUnlock(&q->cond);
}

HWGLoadBatch *HWGLoadQueue_next(HWGLoadQueue *q)
{
    HWGLoadBatch *b;

    hgCondLock(&q->cond);
    while (q->pending == 0 && q->quit == 0)
        hgCondWaitLocked(&q->cond);
    if (q->quit != 0) {
        hgCondUnlock(&q->cond);
        return 0;
    }
    b = q->pending;
    q->pending = b->next;
    b->next = 0;
    hgCondUnlock(&q->cond);
    return b;
}

void HWGLoadQueue_complete(HWGLoadQueue *q, HWGLoadBatch *b)
{
    hgCondLock(&q->cond);
    HWGLoadQueueBatch_append(&q->active, b);
    HWGLoadQueueBatch_setDone(b);
    hgCondNotify(&q->cond);
    hgCondUnlock(&q->cond);
}

void *HWGLoadQueue_run(void *arg)
{
    HWGLoadQueue *q = arg;
    HGError err;
    HWGLoadBatch *b;
    int i;

    hgErrorInit(&err);
    while (!q->quit) {
        b = HWGLoadQueue_next(q);
        if (b == 0)
            break;
        for (i = 0; i < b->count; i++) {
            HWGDrawable *obj;
            char *name;
            HWGPlatform *p;
            void *lib;

            if (q->quit)
                break;
            obj = b->entries[i].object;
            name = b->entries[i].name;
            p = obj->context->display->platform;
            lib = hwgPlatformImageLib(p);

            hwgPlatformCodec(p)->loadFile(lib, &err, obj, name);
            HWGLoadQueueBatch_complete(b, i, &err);
        }
        HWGLoadQueue_complete(q, b);
    }
    return 0;
}

void *hwgLoadQueueContext(HWGLoadQueue *q)
{
    return q->ctx;
}

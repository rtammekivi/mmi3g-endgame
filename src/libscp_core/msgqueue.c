#include <semaphore.h>
#include "scp.h"

int StarRec_PAL_SemaTryWait(StarRec_PAL_Sema sema);

typedef struct MsgQueueEntry {
    int prio;
    void *msg;
    struct MsgQueueEntry *next;
} MsgQueueEntry;

struct MsgQueue {
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Sema msgs;
    sem_t *slots;
    MsgQueueEntry *entries;
    MsgQueueEntry *last;
    MsgQueueEntry *free;
    int count;
    int maxCount;
    unsigned int size;
    int receiving;
    int waiters;
    int prio;
};

typedef struct MsgQueueStatus {
    int count;
    int maxCount;
    unsigned int size;
} MsgQueueStatus;

static int sMsgQueue_Insert(MsgQueue *q, void *msg, int prio)
{
    MsgQueueEntry *e, *p;

    StarRec_PAL_MutexWait(q->mutex);
    if (q->free == NULL) {
        StarRec_PAL_MutexSignal(q->mutex);
        return 6;
    }
    e = q->free;
    q->free = e->next;
    if (q->last != NULL) {
        if (prio >= q->last->prio) {
            e->next = q->last->next;
            q->last->next = e;
            q->last = e;
        } else {
            p = q->last;
            while (p->next != q->last) {
                if (prio < p->next->prio)
                    break;
                p = p->next;
            }
            e->next = p->next;
            p->next = e;
        }
    } else {
        e->next = e;
        q->last = e;
    }
    e->prio = prio;
    e->msg = msg;
    if (++q->count > q->maxCount)
        q->maxCount = q->count;
    StarRec_PAL_SemaSignal(q->msgs);
    StarRec_PAL_MutexSignal(q->mutex);
    return 0;
}

int MsgQueue_Init(MsgQueue **queue, unsigned int size)
{
    MsgQueue *q;
    unsigned int i = 0;

    if (queue == NULL)
        return 1;
    if (size == 0)
        return 7;
    q = internStarRec_PAL_calloc(1, sizeof(MsgQueue));
    if (q == NULL)
        return 3;
    q->size = 0;
    q->count = 0;
    q->maxCount = 0;
    q->receiving = 0;
    q->waiters = 0;
    q->prio = 0;
    q->last = NULL;
    q->free = NULL;
    q->entries = internStarRec_PAL_calloc(size, sizeof(MsgQueueEntry));
    if (q->entries == NULL) {
        internStarRec_PAL_free(q);
        return 3;
    }
    for (i = 1; i < size; i++)
        q->entries[i - 1].next = &q->entries[i];
    q->size = size;
    q->entries[size - 1].next = NULL;
    q->free = q->entries;
    StarRec_PAL_MutexInit(&q->mutex);
    StarRec_PAL_SemaInit(&q->msgs, 0);
    StarRec_PAL_SemaInit((StarRec_PAL_Sema *)&q->slots, size);
    *queue = q;
    return 0;
}

int MsgQueue_SendMsg(MsgQueue *q, void *msg, int prio)
{
    if (q == NULL)
        return 2;
    StarRec_PAL_SemaWait(q->slots);
    return sMsgQueue_Insert(q, msg, prio);
}

int MsgQueue_TrySendMsg(MsgQueue *q, void *msg, int prio)
{
    int ret = 2;
    int err;

    if (q != NULL) {
        err = StarRec_PAL_SemaTryWait(q->slots);
        if (err != 0) {
            if (err == 1)
                ret = 4;
            else
                ret = 6;
        } else {
            return sMsgQueue_Insert(q, msg, prio);
        }
    }
    return ret;
}

int MsgQueue_ReceiveMsg(MsgQueue *q, void **msg)
{
    MsgQueueEntry *e, *last, *p;
    int ret;

    if (q == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(q->mutex);
        if (q->receiving == 1) {
            StarRec_PAL_MutexSignal(q->mutex);
            ret = 6;
        } else {
            q->receiving = 1;
            while (q->waiters != 0) {
                StarRec_PAL_SemaSignal(q->msgs);
                q->waiters--;
            }
            StarRec_PAL_MutexSignal(q->mutex);
            StarRec_PAL_SemaWait(q->msgs);
            StarRec_PAL_MutexWait(q->mutex);
            last = q->last;
            if (last == NULL) {
                StarRec_PAL_MutexSignal(q->mutex);
                ret = 6;
            } else {
                e = last->next;
                p = last;
                if (e != last) {
                    last = e->next;
                    p->next = last;
                } else
                    q->last = NULL;
                q->count--;
                *msg = e->msg;
                e->next = q->free;
                q->free = e;
                StarRec_PAL_SemaSignal(q->slots);
                q->receiving = 0;
                StarRec_PAL_MutexSignal(q->mutex);
                ret = 0;
            }
        }
    }
    return ret;
}

int MsgQueue_ReceiveMsg_by_Prio(MsgQueue *q, void **msg, int prio)
{
    MsgQueueEntry *e, *last, *p;
    int done = 0;

    if (q == NULL)
        return 2;
    if (msg == NULL)
        return 1;
    StarRec_PAL_MutexWait(q->mutex);
    if (q->receiving == 1) {
        StarRec_PAL_MutexSignal(q->mutex);
        return 6;
    }
    q->receiving = 1;
    if (prio > q->prio) {
        while (q->waiters != 0) {
            StarRec_PAL_SemaSignal(q->msgs);
            q->waiters--;
        }
    }
    q->prio = prio;
    StarRec_PAL_MutexSignal(q->mutex);
    while (!done) {
        StarRec_PAL_SemaWait(q->msgs);
        StarRec_PAL_MutexWait(q->mutex);
        last = q->last;
        if (last == NULL) {
            StarRec_PAL_MutexSignal(q->mutex);
            return 6;
        }
        e = last->next;
        p = last;
        __asm__ __volatile__ ("" : "=r" (last));
        if (prio >= e->prio) {
            if (e != p)
                p->next = e->next;
            else
                q->last = NULL;
            done = 1;
            q->count--;
            *msg = e->msg;
            e->next = q->free;
            q->free = e;
            StarRec_PAL_SemaSignal(q->slots);
            q->receiving = 0;
        } else {
            q->waiters++;
        }
        StarRec_PAL_MutexSignal(q->mutex);
    }
    return 0;
}

int MsgQueue_Reset(MsgQueue *q)
{
    MsgQueueEntry *e, *p;
    int i;

    if (q == NULL)
        return 2;
    StarRec_PAL_MutexWait(q->mutex);
    if (q->last != NULL) {
        p = q->last;
        e = p->next;
        q->last = NULL;
        p->next = q->free;
        q->free = e;
        q->count = 0;
    }
    q->maxCount = 0;
    while (StarRec_PAL_SemaTryWait(q->msgs) == 0)
        ;
    while (StarRec_PAL_SemaTryWait(q->slots) == 0)
        ;
    for (i = 0; i < (int)q->size; i++)
        StarRec_PAL_SemaSignal(q->slots);
    q->receiving = 0;
    q->waiters = 0;
    q->prio = 0;
    StarRec_PAL_MutexSignal(q->mutex);
    return 0;
}

int MsgQueue_GetStatus(MsgQueue *q, MsgQueueStatus *status)
{
    if (q == NULL)
        return 2;
    if (status == NULL)
        return 1;
    StarRec_PAL_MutexWait(q->mutex);
    status->size = q->size;
    status->count = q->count;
    status->maxCount = q->maxCount;
    StarRec_PAL_MutexSignal(q->mutex);
    return 0;
}

int MsgQueue_DeInit(MsgQueue **queue)
{
    register MsgQueue *q __asm__ ("r8");
    int ret = 1;

    if (queue != NULL) {
        q = *queue;
        ret = 2;
        if (q != NULL) {
            StarRec_PAL_MutexWait(q->mutex);
            *queue = NULL;
            internStarRec_PAL_free(q->entries);
            q->entries = NULL;
            StarRec_PAL_SemaDeInit((StarRec_PAL_Sema *)&q->slots);
            StarRec_PAL_SemaDeInit(&q->msgs);
            StarRec_PAL_MutexDeInit(&q->mutex);
            internStarRec_PAL_free(q);
            ret = 0;
        }
    }
    return ret;
}

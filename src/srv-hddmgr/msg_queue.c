#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include "hddmgr.h"

#define QUEUE_BLOCKED 1

typedef struct queue_entry {
    int type;
    int size;
    void *msg;
    int pad;
} queue_entry_t;

typedef struct msg_queue {
    queue_entry_t *entries;
    unsigned size;
    unsigned count;
    unsigned head;
    int directSize;
    void *directMsg;
    int directType;
    unsigned flags;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    unsigned timeout;
} msg_queue_t;

int hddMgrQueueInit(void *queue, int count, int arg, int timeout)
{
    msg_queue_t *q = queue;
    int ret = EOK;
    int err;

    if (q == NULL)
        return EINVAL;
    if (q->size != 0)
        return EEXIST;
    q->head = 0;
    q->count = 0;
    q->directSize = 0;
    q->directMsg = NULL;
    if ((q->entries = calloc(count, sizeof(*q->entries))) == NULL) {
        q->entries = NULL;
        q->size = 0;
        return errno;
    }
    q->size = count;
    q->flags = arg;
    q->timeout = timeout;
    if ((err = pthread_mutex_init(&q->mutex, NULL)) != EOK)
        return err;
    if ((ret = pthread_cond_init(&q->cond, NULL)) != EOK)
        return ret;
    return EOK;
}

int hddMgrQueueQuery(void *queue, int what, int *value)
{
    msg_queue_t *q = queue;
    uint64_t timeout;
    unsigned v;
    int ret = EOK;

    if (q == NULL)
        return EINVAL;
    timeout = q->timeout;
    TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_MUTEX, NULL, &timeout, NULL);
    ret = pthread_mutex_lock(&q->mutex);
    TimerTimeout_r(CLOCK_MONOTONIC, 0, NULL, NULL, NULL);
    if (ret != EOK)
        return ret;
    switch (what) {
    case 2:
        v = q->count + q->directSize != 0;
        break;
    case 0:
        v = q->count >= q->size;
        break;
    case 1:
        v = q->count < q->size;
        break;
    case 3:
        v = q->size;
        break;
    case 4:
        v = q->flags;
        break;
    default:
        v = 0;
        break;
    }
    if (value != NULL)
        *value = v;
    pthread_mutex_unlock(&q->mutex);
    return EOK;
}

int hddMgrQueueBlock(void *queue, int block)
{
    msg_queue_t *q = queue;
    uint64_t timeout;
    int ret = EOK;

    if (q == NULL)
        return EINVAL;
    timeout = q->timeout;
    TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_MUTEX, NULL, &timeout, NULL);
    ret = pthread_mutex_lock(&q->mutex);
    TimerTimeout_r(CLOCK_MONOTONIC, 0, NULL, NULL, NULL);
    if (ret != EOK)
        return ret;
    if (block)
        q->flags |= QUEUE_BLOCKED;
    else
        q->flags &= ~QUEUE_BLOCKED;
    pthread_cond_broadcast(&q->cond);
    pthread_mutex_unlock(&q->mutex);
    return EOK;
}

int hddMgrQueuePut(void *queue, void *msg, int size, int type)
{
    msg_queue_t *q = queue;
    uint64_t timeout;
    unsigned tail;
    int ret = EOK;

    if (q == NULL)
        return EINVAL;
    if (msg == NULL || size == 0)
        return EINVAL;
    timeout = q->timeout;
    TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_MUTEX, NULL, &timeout, NULL);
    ret = pthread_mutex_lock(&q->mutex);
    TimerTimeout_r(CLOCK_MONOTONIC, 0, NULL, NULL, NULL);
    if (ret == EOK) {
        if (q->count >= q->size) {
            ret = ENOMEM;
        } else {
            tail = q->head + q->count;
            if (tail >= q->size)
                tail -= q->size;
            q->count++;
            q->entries[tail].type = type;
            q->entries[tail].size = size;
            q->entries[tail].msg = msg;
        }
        pthread_cond_broadcast(&q->cond);
        pthread_mutex_unlock(&q->mutex);
    }
    return ret;
}

int hddMgrQueueHandoff(void *queue, void *msg, int size, int type)
{
    msg_queue_t *q = queue;
    int ret;

    if (q == NULL)
        return EINVAL;
    if (msg == NULL || size == 0)
        return EINVAL;
    if ((ret = pthread_mutex_lock(&q->mutex)) == EOK) {
        while (q->directSize != 0) {
            if ((ret = pthread_cond_wait(&q->cond, &q->mutex)) != EOK)
                break;
        }
        if (ret == EOK) {
            q->directSize = size;
            q->directMsg = msg;
            q->directType = type;
        }
        pthread_cond_broadcast(&q->cond);
        pthread_mutex_unlock(&q->mutex);
    }
    return ret;
}

int hddMgrQueueGet(void *queue, void *msg, void *arg, int *type)
{
    msg_queue_t *q = queue;
    unsigned head;
    int ret;

    if (q == NULL)
        return EINVAL;
    if ((ret = pthread_mutex_lock(&q->mutex)) == EOK) {
        while (q->directSize == 0 && (q->count == 0 || (q->flags & QUEUE_BLOCKED))) {
            if ((ret = pthread_cond_wait(&q->cond, &q->mutex)) != EOK)
                break;
        }
        if (ret == EOK) {
            if (q->directSize != 0) {
                if (arg != NULL)
                    *(int *)arg = q->directSize;
                if (msg != NULL)
                    *(void **)msg = q->directMsg;
                if (type != NULL)
                    *type = q->directType;
                q->directSize = 0;
                q->directMsg = NULL;
            } else {
                head = q->head;
                if (arg != NULL)
                    *(int *)arg = q->entries[head].size;
                if (msg != NULL)
                    *(void **)msg = q->entries[head].msg;
                if (type != NULL)
                    *type = q->entries[head].type;
                head++;
                if (head >= q->size)
                    head -= q->size;
                q->head = head;
                q->count--;
            }
        }
        pthread_cond_broadcast(&q->cond);
        pthread_mutex_unlock(&q->mutex);
    }
    return ret;
}

int hddMgrQueueForEach(void *queue, void *arg, int (*func)(void *, void *, int, int *)) __asm__("FUN_08050e84");
int hddMgrQueueForEach(void *queue, void *arg, int (*func)(void *, void *, int, int *))
{
    msg_queue_t *q = queue;
    uint64_t timeout;
    unsigned head;
    unsigned n;
    int ret = EOK;

    if (q == NULL || arg == NULL || func == NULL)
        return EINVAL;
    timeout = q->timeout;
    TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_MUTEX, NULL, &timeout, NULL);
    ret = pthread_mutex_lock(&q->mutex);
    TimerTimeout_r(CLOCK_MONOTONIC, 0, NULL, NULL, NULL);
    if (ret == EOK) {
        if (q->directSize == 0 || (ret = func(arg, q->directMsg, q->directSize, &q->directType)) == EOK) {
            n = q->count;
            head = q->head;
            while (n != 0) {
                if ((ret = func(arg, q->entries[head].msg, q->entries[head].size, &q->entries[head].type)) != EOK)
                    break;
                head++;
                n--;
                if (head >= q->size)
                    head -= q->size;
            }
        }
        pthread_cond_broadcast(&q->cond);
        pthread_mutex_unlock(&q->mutex);
    }
    return ret;
}

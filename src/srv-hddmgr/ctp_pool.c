#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include "hddmgr.h"

#define CTP_POOL_GROW 7
#define CTP_POOL_SHRINK 5

typedef struct ctp_item {
    struct ctp_item *next;
} ctp_item_t;

typedef struct ctp_pool {
    ctp_item_t *head;
    dispatch_t *dpp;
    pthread_mutex_t mutex;
    int count;
    int arg;
} ctp_pool_t;

int ctpPoolGrow(ctp_pool_t *pool, int n) __asm__("FUN_0805076c");
int ctpPoolGrow(ctp_pool_t *pool, int n)
{
    ctp_item_t *item;
    int i;

    if (pool == NULL)
        return -EINVAL;
    for (i = 0; i < n; i++) {
        if ((item = (ctp_item_t *)dispatch_context_alloc(pool->dpp)) == NULL)
            break;
        item->next = pool->head;
        pool->head = item;
    }
    pool->count += i;
    if (i == 0)
        return -ENOMEM;
    return i;
}

int ctpPoolShrink(ctp_pool_t *pool, int n) __asm__("FUN_080507c0");
int ctpPoolShrink(ctp_pool_t *pool, int n)
{
    ctp_item_t *next;
    int i;

    if (pool == NULL)
        return 0;
    if (n > pool->count)
        n = pool->count;
    for (i = 0; i < n; i++) {
        if (pool->head == NULL)
            break;
        next = pool->head->next;
        dispatch_context_free((dispatch_context_t *)pool->head);
        pool->head = next;
    }
    pool->count -= i;
    return i;
}

dispatch_context_t *hddMgrEventGetContext(void *queue)
{
    ctp_pool_t *pool = queue;
    ctp_item_t *item;
    int n;

    if (pool == NULL)
        return NULL;
    if (pthread_mutex_lock(&pool->mutex) != EOK)
        return NULL;
    if (pool->count == 0) {
        n = ctpPoolGrow(pool, CTP_POOL_GROW);
        if (n < 0) {
            hddMgrLogError(0, "ctp_pool: failed allocating new items, error<%s>", strerror(-n));
            pthread_mutex_unlock(&pool->mutex);
            return NULL;
        }
        if (n < CTP_POOL_GROW)
            hddMgrLogWarning(0, "ctp_pool: allocated just %u new items, instead of %u requested.", n, CTP_POOL_GROW);
    }
    item = pool->head;
    if (item == NULL) {
        pthread_mutex_unlock(&pool->mutex);
        return NULL;
    }
    pool->head = item->next;
    pool->count--;
    pthread_mutex_unlock(&pool->mutex);
    return (dispatch_context_t *)item;
}

void hddMgrEventFreeContext(void *queue, dispatch_context_t *ctp)
{
    ctp_pool_t *pool = queue;
    ctp_item_t *item = (ctp_item_t *)ctp;
    int n;

    if (pool == NULL || item == NULL)
        return;
    if (pthread_mutex_lock(&pool->mutex) != EOK)
        return;
    item->next = pool->head;
    pool->head = item;
    if (++pool->count > CTP_POOL_GROW) {
        n = ctpPoolShrink(pool, CTP_POOL_SHRINK);
        if (n != CTP_POOL_SHRINK)
            hddMgrLogWarning(0, "ctp_pool: Release just %u new items, instead of %u requested.", n, CTP_POOL_SHRINK);
    }
    pthread_mutex_unlock(&pool->mutex);
}

int hddMgrEventInit(void *queue, dispatch_t *dpp, int arg)
{
    ctp_pool_t *pool = queue;
    int ret;

    if (dpp == NULL || pool == NULL)
        return EINVAL;
    if ((ret = pthread_mutex_init(&pool->mutex, NULL)) != EOK)
        return ret;
    if ((ret = pthread_mutex_lock(&pool->mutex)) != EOK)
        return ret;
    pool->head = NULL;
    pool->count = 0;
    pool->dpp = dpp;
    pool->arg = arg;
    ret = ctpPoolGrow(pool, CTP_POOL_GROW);
    if (ret > 0 && ret < CTP_POOL_GROW)
        hddMgrLogWarning(0, "ctp_pool: allocated just %u new items, instead of %u requested.", ret, CTP_POOL_GROW);
    pthread_mutex_unlock(&pool->mutex);
    if (ret > 0)
        return EOK;
    return -ret;
}

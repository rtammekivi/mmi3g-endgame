#include "mmf_mra.h"

int MmfAllocateMraPool(struct mmf_mra_pool **out, int count, int nelems)
{
    struct mmf_mra_pool *pool;
    struct mmf_mra *mra = NULL;
    struct mmf_mra_elem *elems = NULL;
    int rc;
    int i;

    if (out == NULL || count == 0 || nelems == 0)
        return EINVAL;
    pool = calloc(1, sizeof *pool);
    if (pool == NULL || (mra = calloc(count, sizeof *mra)) == NULL
        || (elems = calloc(count * nelems, sizeof *elems)) == NULL) {
        rc = ENOMEM;
    } else {
        rc = pthread_mutex_init(&pool->mutex, NULL);
        if (rc == 0) {
            rc = pthread_cond_init(&pool->cond, NULL);
            if (rc == 0) {
                pool->count = count;
                pool->nelems = nelems;
                pool->elems = elems;
                pool->mras = mra;
                pool->free = mra;
                for (i = 0; i < count; i++, mra++, elems += nelems) {
                    mra->elems = elems;
                    mra->nelems = nelems;
                    if (i + 1 < count)
                        mra->next = mra + 1;
                    if (i != 0)
                        mra->prev = mra - 1;
                }
                *out = pool;
                return 0;
            }
            pthread_mutex_destroy(&pool->mutex);
        }
    }
    *out = NULL;
    free(mra);
    free(elems);
    free(pool);
    return rc;
}

int MmfFreeMraPool(struct mmf_mra_pool *pool)
{
    if (pool == NULL)
        return EINVAL;
    pthread_mutex_destroy(&pool->mutex);
    pthread_cond_destroy(&pool->cond);
    free(pool->mras);
    free(pool->elems);
    free(pool);
    return 0;
}

int MmfAcquireMra(struct mmf_mra_pool *pool, struct mmf_mra **out, int nowait)
{
    struct mmf_mra *mra = NULL;

    if (pool == NULL || out == NULL)
        return EINVAL;
    *out = mra;
    if (pool->free == NULL && nowait)
        return EAGAIN;
    pthread_mutex_lock(&pool->mutex);
    while (pool->free == NULL)
        pthread_cond_wait(&pool->cond, &pool->mutex);
    *out = pool->free;
    mra = pool->free;
    pool->free = mra->next;
    if (pool->free)
        pool->free->prev = NULL;
    mra->next = pool->used;
    mra->prev = NULL;
    if (pool->used)
        pool->used->prev = mra;
    pool->used = mra;
    mra->pool = pool;
    pthread_mutex_unlock(&pool->mutex);
    return 0;
}

int MmfReleaseMra(struct mmf_mra *mra, struct mmf_buffer_iface *iface)
{
    struct mmf_mra_pool *pool;
    int i = 0;

    if (mra == NULL)
        return EINVAL;
    pool = mra->pool;
    mra->pool = NULL;
    pthread_mutex_lock(&pool->mutex);
    for (; i < 4; i++) {
        if (mra->bufs[i])
            iface->release(mra->bufs[i]);
        mra->bufs[i] = NULL;
    }
    mra->used = 0;
    if (mra->next)
        mra->next->prev = mra->prev;
    if (mra->prev)
        mra->prev->next = mra->next;
    else
        pool->used = mra->next;
    mra->next = pool->free;
    mra->prev = NULL;
    if (pool->free)
        pool->free->prev = mra;
    else
        pthread_cond_signal(&pool->cond);
    pool->free = mra;
    pthread_mutex_unlock(&pool->mutex);
    return 0;
}

int MmfSetMraBufferElement(struct mmf_mra *mra, int index, struct mmf_buffer_iface *iface,
                           struct mmf_buffer *buf, char *ptr, unsigned len)
{
    int found = 0;
    int i = 0;

    if (mra == NULL || iface == NULL || buf == NULL || ptr == NULL)
        return EINVAL;
    if (index >= mra->pool->nelems)
        return 41;
    switch (index) {
    case -1:
        mra->used = 0;
        index = 0;
        break;
    case -2:
        if (mra->used >= (unsigned)mra->pool->nelems)
            return EINVAL;
        index = mra->used;
        break;
    default:
        if (index < 0)
            return EINVAL;
        break;
    }
    for (i = 0; i < 4; i++) {
        if (buf == mra->bufs[i]) {
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 4; i++) {
            if (mra->bufs[i] == NULL) {
                mra->bufs[i] = buf;
                iface->addref(buf);
                break;
            }
        }
        if (i > 3)
            return EINVAL;
    }
    mra->elems[index].ptr = ptr;
    mra->elems[index].info = len;
    if ((unsigned)index >= mra->used)
        mra->used++;
    return 0;
}

int MmfSetMraPropertyElement(struct mmf_mra *mra, int index, unsigned type, char *value, short extra)
{
    if (mra == NULL || (type & 0x7f) == 0)
        return EINVAL;
    if (index >= mra->pool->nelems)
        return 41;
    switch (index) {
    case -1:
        mra->used = 0;
        index = 0;
        break;
    case -2:
        if (mra->used >= (unsigned)mra->pool->nelems)
            return 41;
        index = mra->used;
        break;
    default:
        if (index < 0)
            return EINVAL;
        break;
    }
    mra->elems[index].ptr = value;
    mra->elems[index].info = 0x80000000 | ((type & 0x7f) << 24) | (unsigned short)extra;
    if ((unsigned)index >= mra->used)
        mra->used++;
    return 0;
}

int MmfGetMraPropertyElement(struct mmf_mra *mra, int index, int *type, char **value, short *extra)
{
    if (mra == NULL || type == NULL)
        return EINVAL;
    if (index < 0 || (unsigned)index >= mra->used)
        return 41;
    *type = MRA_ELEM_TYPE(mra->elems[index].info);
    if (value)
        *value = mra->elems[index].ptr;
    if (extra)
        *extra = *(short *)&mra->elems[index].info;
    return 0;
}

int MmfGetMraBufferElement(struct mmf_mra *mra, unsigned index, struct mmf_buffer **buf, char **ptr, unsigned *len)
{
    char *p;
    unsigned n;
    int i;

    if (mra == NULL)
        return EINVAL;
    if (index >= mra->used)
        return 41;
    if (MRA_ELEM_TYPE(mra->elems[index].info) != 1)
        return EINVAL;
    p = mra->elems[index].ptr;
    n = mra->elems[index].info;
    if (buf) {
        for (i = 0; i < 4; i++) {
            struct mmf_buffer *b = mra->bufs[i];

            if (b && b->start <= p && p + n <= b->start + b->size)
                *buf = b;
        }
    }
    if (ptr)
        *ptr = p;
    if (len)
        *len = n;
    return 0;
}

int MmfGetMraElementType(struct mmf_mra *mra, unsigned index, int *type)
{
    if (mra == NULL || type == NULL)
        return EINVAL;
    if (index >= mra->used)
        return 41;
    *type = MRA_ELEM_TYPE(mra->elems[index].info);
    return 0;
}

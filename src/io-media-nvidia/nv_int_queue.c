/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_iqueue;

struct nv_iqueue_listener_ops {
    void *r0;
    void *r1;
    void (*not_empty)(void *l, struct nv_iqueue *q);
    void (*not_full)(void *l, struct nv_iqueue *q);
};

struct nv_iqueue_listener {
    struct nv_iqueue_listener_ops *ops;
};

struct nv_iqueue {
    void **buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    struct nv_iqueue_listener *listener;
};

int nedl_sem_wait(void *s, int timeout) __asm__("FUN_08165dc0");
void nedl_sem_post(void *s) __asm__("FUN_08165d60");
void nedl_mutex_lock(void *m) __asm__("FUN_08165460");
void nedl_mutex_unlock(void *m) __asm__("FUN_08165540");

int nv_iqueue_get(struct nv_iqueue *q, void **v, int timeout) __asm__("FUN_080a1fa0");
int nv_iqueue_drop(struct nv_iqueue *q) __asm__("FUN_080a2080");
int nv_iqueue_put(struct nv_iqueue *q, void *const *v, int timeout) __asm__("FUN_080a2160");

int nv_iqueue_get(struct nv_iqueue *q, void **v, int timeout)
{
    int was_full;

    if (!nedl_sem_wait(q->used_sem, timeout))
        return 0;
    was_full = 0;
    nedl_mutex_lock(q->mutex);
    *v = q->buf[q->rd++];
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    nedl_sem_post(q->free_sem);
    nedl_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->ops->not_full(q->listener, q);
    return 1;
}

int nv_iqueue_drop(struct nv_iqueue *q)
{
    int was_full;

    if (!nedl_sem_wait(q->used_sem, 0))
        return 0;
    was_full = 0;
    nedl_mutex_lock(q->mutex);
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    nedl_sem_post(q->free_sem);
    nedl_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->ops->not_full(q->listener, q);
    return 1;
}

int nv_iqueue_put(struct nv_iqueue *q, void *const *v, int timeout)
{
    int was_empty;

    if (!nedl_sem_wait(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    nedl_mutex_lock(q->mutex);
    q->buf[q->wr++] = *v;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    nedl_sem_post(q->used_sem);
    nedl_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->ops->not_empty(q->listener, q);
    return 1;
}

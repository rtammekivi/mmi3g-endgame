/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_wcmd {
    int type;
    int arg;
    int v[5];
    void *done;
    int x32;
    float f;
};

struct nv_cqueue;

struct nv_cqueue_listener_ops {
    void *r0;
    void *r1;
    void (*not_empty)(void *l, struct nv_cqueue *q);
    void (*not_full)(void *l, struct nv_cqueue *q);
};

struct nv_cqueue_listener {
    struct nv_cqueue_listener_ops *ops;
};

struct nv_cqueue {
    struct nedl_wcmd *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned long size;
    unsigned long count;
    unsigned long rd;
    unsigned long wr;
    struct nv_cqueue_listener *listener;
};

struct nv_pqueue {
    void **buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    struct nv_cqueue_listener *listener;
};

int nedl_sem_wait(void *s, int timeout) __asm__("FUN_08165dc0");
void nedl_sem_post(void *s) __asm__("FUN_08165d60");
void nedl_mutex_lock(void *m) __asm__("FUN_08165460");
void nedl_mutex_unlock(void *m) __asm__("FUN_08165540");

int nedl_queue_wait(struct nv_cqueue *q, struct nedl_wcmd *c, int timeout) __asm__("FUN_080a2360");
int nv_cqueue_put(struct nv_cqueue *q, const struct nedl_wcmd *c, int timeout) __asm__("FUN_080a2460");
int nv_pqueue_unget(struct nv_pqueue *q, void *const *v, int timeout) __asm__("FUN_080a2540");

int nedl_queue_wait(struct nv_cqueue *q, struct nedl_wcmd *c, int timeout)
{
    int was_full;

    if (!nedl_sem_wait(q->used_sem, timeout))
        return 0;
    was_full = 0;
    nedl_mutex_lock(q->mutex);
    *c = q->buf[q->rd++];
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

int nv_cqueue_put(struct nv_cqueue *q, const struct nedl_wcmd *c, int timeout)
{
    int was_empty;

    if (!nedl_sem_wait(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    nedl_mutex_lock(q->mutex);
    q->buf[q->wr++] = *c;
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

int nv_pqueue_unget(struct nv_pqueue *q, void *const *v, int timeout)
{
    int was_empty;

    if (!nedl_sem_wait(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    nedl_mutex_lock(q->mutex);
    q->rd = q->rd + q->size - 1;
    if (q->rd >= q->size)
        q->rd -= q->size;
    q->buf[q->rd] = *v;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    nedl_sem_post(q->used_sem);
    nedl_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->ops->not_empty(q->listener, (struct nv_cqueue *)q);
    return 1;
}

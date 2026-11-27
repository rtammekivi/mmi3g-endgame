/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ev32 {
    unsigned long long key;
    int d[6];
};

struct ev_queue;

struct ev_queue_listener_ops {
    void *r0;
    void *r1;
    void (*not_empty)(void *l, struct ev_queue *q);
    void (*not_full)(void *l, struct ev_queue *q);
};

struct ev_queue_listener {
    struct ev_queue_listener_ops *ops;
};

struct ev_queue {
    struct ev32 *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    struct ev_queue_listener *listener;
};

int sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void sem_post(void *s) __asm__("FUN_08165d60");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");

int ev_queue_get(struct ev_queue *q, struct ev32 *m, int timeout) __asm__("FUN_080b4f60");
int ev_queue_put(struct ev_queue *q, const struct ev32 *m, int timeout) __asm__("FUN_080b5060");

int ev_queue_get(struct ev_queue *q, struct ev32 *m, int timeout)
{
    int was_full;

    if (!sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    mutex_lock(q->mutex);
    *m = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    sem_post(q->free_sem);
    mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->ops->not_full(q->listener, q);
    return 1;
}

int ev_queue_put(struct ev_queue *q, const struct ev32 *m, int timeout)
{
    int was_empty;

    if (!sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    mutex_lock(q->mutex);
    q->buf[q->wr] = *m;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    sem_post(q->used_sem);
    mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->ops->not_empty(q->listener, q);
    return 1;
}

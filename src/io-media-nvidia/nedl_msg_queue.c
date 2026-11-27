/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct nedl_guard {
    int x[2];
};

struct nedl_queue;

struct nedl_queue_listener_ops {
    void *r0;
    void *r1;
    void (*not_empty)(void *l, struct nedl_queue *q);
    void (*not_full)(void *l, struct nedl_queue *q);
};

struct nedl_queue_listener {
    struct nedl_queue_listener_ops *ops;
};

struct nedl_queue {
    struct nedl_msg *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    struct nedl_queue_listener *listener;
};

int nedl_sem_wait(void *s, int timeout) __asm__("FUN_08165dc0");
void nedl_sem_post(void *s) __asm__("FUN_08165d60");
void nedl_mutex_lock(void *m) __asm__("FUN_08165460");
void nedl_mutex_unlock(void *m) __asm__("FUN_08165540");
void nedl_guard_enter(struct nedl_guard *g, void *mtx) __asm__("FUN_08165640");
void nedl_guard_leave(struct nedl_guard *g) __asm__("FUN_08165740");

int nedl_queue_get(struct nedl_queue *q, struct nedl_msg *m, int timeout) __asm__("FUN_080a1d80");
int nedl_queue_put(struct nedl_queue *q, const struct nedl_msg *m, int timeout) __asm__("FUN_080a1e60");
unsigned nedl_queue_count(struct nedl_queue *q) __asm__("FUN_080a1f60");

int nedl_queue_get(struct nedl_queue *q, struct nedl_msg *m, int timeout)
{
    int was_full;

    if (!nedl_sem_wait(q->used_sem, timeout))
        return 0;
    was_full = 0;
    nedl_mutex_lock(q->mutex);
    *m = q->buf[q->rd];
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

int nedl_queue_put(struct nedl_queue *q, const struct nedl_msg *m, int timeout)
{
    int was_empty;

    if (!nedl_sem_wait(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    nedl_mutex_lock(q->mutex);
    q->buf[q->wr] = *m;
    q->wr++;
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

unsigned nedl_queue_count(struct nedl_queue *q)
{
    struct nedl_guard g;
    unsigned n;

    nedl_guard_enter(&g, q->mutex);
    n = q->count;
    nedl_guard_leave(&g);
    return n;
}

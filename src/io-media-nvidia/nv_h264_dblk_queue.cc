/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ge_item {
    int d[12];
};

struct ge_listener;
struct ge_listener_vt {
    void *r0;
    void *r1;
    void (*not_empty)(ge_listener *l, void *q);
    void (*not_full)(ge_listener *l, void *q);
};
struct ge_listener {
    ge_listener_vt *vt;
};

struct ge_queue {
    ge_item *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    ge_listener *listener;
};

int ge_sem_wait(void *s, int timeout) __asm__("FUN_08165dc0");
void ge_sem_post(void *s) __asm__("FUN_08165d60");
void ge_mutex_lock(void *m) __asm__("FUN_08165460");
void ge_mutex_unlock(void *m) __asm__("FUN_08165540");

int ge_q_get(ge_queue *q, ge_item *v, int timeout) __asm__("FUN_081e9a80");
int ge_q_get(ge_queue *q, ge_item *v, int timeout)
{
    int was_full;

    if (!ge_sem_wait(q->used_sem, timeout))
        return 0;
    was_full = 0;
    ge_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    ge_sem_post(q->free_sem);
    ge_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

int ge_q_put(ge_queue *q, const ge_item *v, int timeout) __asm__("FUN_081e9ba0");
int ge_q_put(ge_queue *q, const ge_item *v, int timeout)
{
    int was_empty;

    if (!ge_sem_wait(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    ge_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    ge_sem_post(q->used_sem);
    ge_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

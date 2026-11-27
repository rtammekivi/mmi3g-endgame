/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_QListener;
struct hc_QListenerVt {
    void *r0;
    void *r1;
    void (*not_empty)(hc_QListener *l, void *q);
    void (*not_full)(hc_QListener *l, void *q);
};
struct hc_QListener {
    hc_QListenerVt *vt;
};

struct hc_BQueue {
    unsigned char *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    hc_QListener *listener;
};

int hc_sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void hc_sem_post(void *s) __asm__("FUN_08165d60");
void hc_mutex_lock(void *m) __asm__("FUN_08165460");
void hc_mutex_unlock(void *m) __asm__("FUN_08165540");

int hc_bqueue_put(hc_BQueue *q, const unsigned char *v, int timeout) __asm__("FUN_0824d520");
int hc_bqueue_put(hc_BQueue *q, const unsigned char *v, int timeout)
{
    int was_empty;

    if (!hc_sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    hc_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    hc_sem_post(q->used_sem);
    hc_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

int hc_bqueue_get(hc_BQueue *q, unsigned char *v, int timeout) __asm__("FUN_0824d5e0");
int hc_bqueue_get(hc_BQueue *q, unsigned char *v, int timeout)
{
    int was_full;

    if (!hc_sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    hc_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    hc_sem_post(q->free_sem);
    hc_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

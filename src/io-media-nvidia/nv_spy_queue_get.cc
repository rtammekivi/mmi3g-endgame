/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSpyMsg {
    void *d[3];
};

struct QListener;
struct QListenerVt {
    void *r0;
    void *r1;
    void (*not_empty)(QListener *l, void *q);
    void (*not_full)(QListener *l, void *q);
};
struct QListener {
    QListenerVt *vt;
};

struct NvSpyQueue {
    NvSpyMsg *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

int sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void sem_post(void *s) __asm__("FUN_08165d60");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");

int nv_spy_queue_get(NvSpyQueue *q, NvSpyMsg *v, int timeout) __asm__("FUN_0816ce80");
int nv_spy_queue_get(NvSpyQueue *q, NvSpyMsg *v, int timeout)
{
    int was_full;

    if (!sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    mutex_lock(q->mutex);
    *v = q->buf[q->rd++];
    unsigned rd = q->rd;
    unsigned size = q->size;
    if (rd >= size)
        q->rd = rd - size;
    if (q->count == size)
        was_full = 1;
    q->count--;
    sem_post(q->free_sem);
    mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

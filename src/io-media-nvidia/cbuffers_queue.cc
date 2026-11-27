/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

struct CBuffer;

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

struct CNvQueue {
    CBuffer **buf;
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

void q_flush(CNvQueue *q) __asm__("FUN_08107940");
void q_flush(CNvQueue *q)
{
    while (sem_wait_to(q->used_sem, 0)) {
        mutex_lock(q->mutex);
        q->rd++;
        if (q->rd >= q->size)
            q->rd -= q->size;
        q->count--;
        sem_post(q->free_sem);
        mutex_unlock(q->mutex);
    }
}

int q_put(CNvQueue *q, CBuffer *const *v, int timeout) __asm__("FUN_081079e0");
int q_put(CNvQueue *q, CBuffer *const *v, int timeout)
{
    int was_empty;

    if (!sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    mutex_lock(q->mutex);
    q->buf[q->wr++] = *v;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    sem_post(q->used_sem);
    mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

void q_listener_dtor(void **p) __asm__("FUN_08107aa0");
void q_listener_dtor(void **p)
{
    *p = (void *)0x082b0d10;
}

void q_listener_ddtor(void **p) __asm__("FUN_08107ac0");
void q_listener_ddtor(void **p)
{
    *p = (void *)0x082b0d10;
    _ZdlPv(p);
}

int q_get(CNvQueue *q, CBuffer **v, int timeout) __asm__("FUN_08107ae0");
int q_get(CNvQueue *q, CBuffer **v, int timeout)
{
    int was_full;

    if (!sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    mutex_lock(q->mutex);
    *v = q->buf[q->rd++];
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    sem_post(q->free_sem);
    mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

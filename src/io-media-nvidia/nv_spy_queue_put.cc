/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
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

int nv_spy_queue_put(NvSpyQueue *q, const NvSpyMsg *v, int timeout) __asm__("FUN_0816d3c0");
int nv_spy_queue_put(NvSpyQueue *q, const NvSpyMsg *v, int timeout)
{
    int was_empty;

    if (!sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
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
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

extern "C" void _ZdlPv(void *p);

struct INvIface {
    void *vt;
};

void inv_serializer_dtor(INvIface *p)
{
    p->vt = (void *)0x082b5f44;
}

void inv_serializer_delete(INvIface *p)
{
    p->vt = (void *)0x082b5f44;
    _ZdlPv(p);
}

void inv_spy_server_dtor(INvIface *p)
{
    p->vt = (void *)0x082b5efc;
}

void inv_spy_server_delete(INvIface *p)
{
    p->vt = (void *)0x082b5efc;
    _ZdlPv(p);
}

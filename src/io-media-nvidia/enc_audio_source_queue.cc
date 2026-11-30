/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZN7CThreadC2EPKcii=0x08166c80 _ZTV14EncAudioSource=0x082adb58 */
extern "C" void _ZdlPv(void *p);

struct Frame16 {
    void *d[4];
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

struct FrameQueue {
    Frame16 *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

struct PtrQueue {
    void **buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

struct Lock {
    int d[2];
};

int sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void sem_post(void *s) __asm__("FUN_08165d60");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");
void lock_ctor(Lock *l, void *m) __asm__("FUN_08165640");
void lock_dtor(Lock *l) __asm__("FUN_08165740");
int thread_prio(int p) __asm__("FUN_080a2900");
extern const char s_082adb9c[] __asm__("s_082adb9c");

int fq_get(FrameQueue *q, Frame16 *v, int timeout) __asm__("FUN_080e2300");
int fq_get(FrameQueue *q, Frame16 *v, int timeout)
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

int pq_peek(PtrQueue *q, void **v) __asm__("FUN_080e2400");
int pq_peek(PtrQueue *q, void **v)
{
    Lock l;

    lock_ctor(&l, q->mutex);
    if (q->count == 0) {
        lock_dtor(&l);
        return 0;
    }
    *v = q->buf[q->rd];
    lock_dtor(&l);
    return 1;
}

int pq_drop(PtrQueue *q) __asm__("FUN_080e2460");
int pq_drop(PtrQueue *q)
{
    int was_full;

    if (!sem_wait_to(q->used_sem, 0))
        return 0;
    was_full = 0;
    mutex_lock(q->mutex);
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
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

int pq_get(PtrQueue *q, void **v, int timeout) __asm__("FUN_080e2540");
int pq_get(PtrQueue *q, void **v, int timeout)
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

void pq_flush(PtrQueue *q) __asm__("FUN_080e2620");
void pq_flush(PtrQueue *q)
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

int fq_put(FrameQueue *q, const Frame16 *v, int timeout) __asm__("FUN_080e26c0");
int fq_put(FrameQueue *q, const Frame16 *v, int timeout)
{
    int was_empty;

    if (!sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    mutex_lock(q->mutex);
    unsigned i = q->wr++;
    q->buf[i] = *v;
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

unsigned pq_count(PtrQueue *q) __asm__("FUN_080e27a0");
unsigned pq_count(PtrQueue *q)
{
    Lock l;
    unsigned r;

    lock_ctor(&l, q->mutex);
    r = q->count;
    lock_dtor(&l);
    return r;
}

void src_base_dtor(void **p) __asm__("FUN_080e27e0");
void src_base_dtor(void **p)
{
    *p = (void *)0x082adb14;
}

void src_base_ddtor(void **p) __asm__("FUN_080e2800");
void src_base_ddtor(void **p)
{
    *p = (void *)0x082adb14;
    _ZdlPv(p);
}

struct CThread {
    CThread(const char *name, int prio, int x);
    virtual ~CThread();
    void Stop();
    int x4[16];
};

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
};

struct EncAudioSource : CThread {
    EncAudioSource();
    virtual void key();
    virtual ~EncAudioSource();
    INvRefCount *x44;
};

EncAudioSource::EncAudioSource() : CThread(s_082adb9c, thread_prio(10), 0)
{
    x44 = 0;
}

EncAudioSource::~EncAudioSource()
{
    Stop();
    if (x44) {
        x44->Release();
        x44 = 0;
    }
}

__asm__(".set _ZN7CThreadC2EPKcii, FUN_08166c80\n\t.set _ZTV14EncAudioSource, d_082adb58");
__asm__(".set _ZN7CThreadD2Ev, FUN_08167780\n\t.set _ZN7CThread4StopEv, FUN_081680e0");
__asm__(".global FUN_080e2860\n.set FUN_080e2860, _ZN14EncAudioSourceC1Ev");
__asm__(".global FUN_080e28a0\n.set FUN_080e28a0, _ZN14EncAudioSourceD2Ev");
__asm__(".global FUN_080e2980\n.set FUN_080e2980, _ZN14EncAudioSourceD1Ev");
__asm__(".global FUN_080e2a60\n.set FUN_080e2a60, _ZN14EncAudioSourceD0Ev");

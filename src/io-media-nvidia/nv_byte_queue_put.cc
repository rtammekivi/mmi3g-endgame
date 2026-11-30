/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueIhEC1Ej=FUN_0824d280,_ZN8hc_QueueIhED1Ev=FUN_0824d3e0 -lsda=FUN_0824d280=d_0837ef78,FUN_0824d3e0=d_0837ef82 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
struct hc_Mutex {
    int d[2];
    hc_Mutex();
    ~hc_Mutex();
};
__asm__(".set _ZN8hc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");

struct hc_Sem {
    int d[2];
    hc_Sem(unsigned init, unsigned max);
    ~hc_Sem();
};
__asm__(".set _ZN6hc_SemC1Ejj, FUN_08165c00");
__asm__(".set _ZN6hc_SemD1Ev, FUN_08165d00");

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

int hc_bqueue_put(hc_BQueue *q, const unsigned char *v, int timeout) __asm__("FUN_0824d1c0");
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

template <class T> struct hc_Queue {
    T *buf;
    hc_Mutex mutex;
    hc_Sem free_sem;
    hc_Sem used_sem;
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    hc_QListener *listener;
    hc_Queue(unsigned n);
    ~hc_Queue();
};

template <class T> hc_Queue<T>::hc_Queue(unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = 0;
    buf = new T[n];
}

template <class T> hc_Queue<T>::~hc_Queue()
{
    if (buf)
        delete[] buf;
}

template hc_Queue<unsigned char>::hc_Queue(unsigned n);
template hc_Queue<unsigned char>::~hc_Queue();

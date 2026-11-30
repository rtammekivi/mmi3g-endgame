/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI7hc_MsgEEC1Ej=FUN_0824b100,_ZN8hc_QueueI7hc_MsgEED1Ev=FUN_0824b280,_ZN9hc_WorkerD1Ev=FUN_0824b3c0,_ZN9hc_WorkerD0Ev=FUN_0824b480 -lsda=FUN_0824b100=d_0837ef0f,FUN_0824b280=d_0837ef19,FUN_0824b3c0=d_0837ef27,FUN_0824b480=d_0837ef2d */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 _ZdlPv=0x08045420 _ZN9hc_ThreadD2Ev=0x08167780 */
inline void *operator new(unsigned, void *p) throw() { return p; }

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

struct hc_Thread {
    hc_Thread();
    virtual ~hc_Thread();
    int pad[15];
};
__asm__(".set _ZN9hc_ThreadD2Ev, FUN_08167780");
__asm__(".set _ZTV9hc_Worker, 0x082bf4ec");
__asm__(".set _ZN8hc_QueueI7hc_MsgEED1Ev, FUN_0824b280");
struct hc_Msg {
    long long d;
};

struct hc_MsgE {
    int a;
    int b;
    hc_MsgE() { b = 0; a = 0; }
};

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

struct hc_QueueRaw {
    hc_Msg *buf;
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

int hc_queue_put(hc_QueueRaw *q, const hc_Msg *v, int timeout) __asm__("FUN_0824b040");
int hc_queue_put(hc_QueueRaw *q, const hc_Msg *v, int timeout)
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

struct hc_Worker : hc_Thread {
    hc_Queue<hc_MsgE> queue;
    hc_Worker() : queue(16) {}
};

template hc_Queue<hc_MsgE>::hc_Queue(unsigned n);
template hc_Queue<hc_MsgE>::~hc_Queue();
template <class T> void _mq_new(void *p) { new (p) T(); }
template void _mq_new<hc_Worker>(void *p);

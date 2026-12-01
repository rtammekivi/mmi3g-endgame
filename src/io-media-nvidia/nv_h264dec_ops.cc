/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI8h264_frmEC1Ej=FUN_0812b4e0,_ZN8hc_QueueI8h264_frmED1Ev=FUN_0812b660,_ZN8hc_QueueIP8h264_bufEC1EP12hc_QListenerj=FUN_0812b7a0,_ZN8hc_QueueIP8h264_bufED1Ev=FUN_0812b900 -lsda=FUN_0812b4e0=d_0837c3b6,FUN_0812b660=d_0837c3c0,FUN_0812b7a0=d_0837c3c8,FUN_0812b900=d_0837c3d2 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
struct Frame16 {
    void *d[4];
};

struct HdMsg {
    int type;
    int done;
    void *buf;
    int len;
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
    HdMsg *buf;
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

struct HdOwner;

struct HdDec;
struct HdDecVt {
    void (*start)(HdDec *d);
    int (*set_param)(HdDec *d, int i, int v);
    int (*set_prop)(HdDec *d, int id, int v);
    int (*f3)(HdDec *d, int a, int b);
    int (*f4)(HdDec *d, int a, int b);
    void (*decode)(HdDec *d, int len, void *buf);
    int (*f6)(HdDec *d);
    int (*f7)(HdDec *d);
    int (*f8)(HdDec *d);
    int (*f9)(HdDec *d, int a, int b);
    int (*f10)(HdDec *d);
    int (*f11)(HdDec *d);
    int (*attach)(HdDec *d, HdOwner *o);
    void *v13[2];
    int (*release)(HdDec *d);
};
struct HdDec {
    HdDecVt *vt;
};

struct HdThread;
struct HdThreadVt {
    void *v[4];
    void (*wake)(HdThread *t);
};
struct HdThread {
    HdThreadVt *vt;
    int pad[15];
};

struct NvSignal;
struct NvSignalVt {
    void *v[7];
    int (*post)(NvSignal *s, int done);
};
struct NvSignal {
    NvSignalVt *vt;
};

struct HdBase {
    void *vptr;
};

struct HdIface {
    void *ivptr;
};

struct H264Dec : HdBase, HdThread, HdIface {
    HdOwner *owner;
    HdDec *dec;
    int event[2];
    PtrQueue *freeq;
    FrameQueue msgq;
    int params[11];
    int flushing;
    int F3(int a, int b) __asm__("FUN_0812acc0");
    int F4(int a, int b) __asm__("FUN_0812ace0");
    int F9(int a, int b) __asm__("FUN_0812ad00");
    int SetParam(int i, int v) __asm__("FUN_0812ad20");
    int GetBuf(void **out, int *size) __asm__("FUN_0812ae80");
    int Push(int len, void *buf) __asm__("FUN_0812af20");
    int PushEos() __asm__("FUN_0812af60");
    int Process() __asm__("FUN_0812afa0");
    int Signal() __asm__("FUN_0812b0c0");
    void Nop() __asm__("FUN_0812b0e0");
    int F10() __asm__("FUN_0812b100");
    int F11() __asm__("FUN_0812b120");
};

HdDec *h264_create(void) __asm__("FUN_081cd3c0");
HdDec *h264_create2(void) __asm__("FUN_081db3c0");
int sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void sem_post(void *s) __asm__("FUN_08165d60");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");
int ev_wait(void *e, int timeout) __asm__("FUN_08165a00");
int ev_signal(void *e) __asm__("FUN_08165a80");
void ev_reset(void *e) __asm__("FUN_08165ae0");
int pq_put(PtrQueue *q, void *const *v, int timeout) __asm__("FUN_0812ba40");
int pq_get(PtrQueue *q, void **v, int timeout) __asm__("FUN_0812b1c0");
int fq_put(FrameQueue *q, const HdMsg *v, int timeout) __asm__("FUN_0812b2a0");
int fq_get(FrameQueue *q, HdMsg *v, int timeout) __asm__("FUN_0812b380");
NvSignal *nv_signal_get(void) __asm__("FUN_08162ee0");
extern int nv_no_done __asm__("d_082b5314");
void h264dec_dtor(char *p) __asm__("FUN_0812a460");
void h264dec_ddtor(char *p) __asm__("FUN_0812a6e0");

int H264Dec::GetBuf(void **out, int *size)
{
    void *p;

    while (!pq_get(freeq, &p, 0)) {
        ev_wait(event, -1);
        ev_reset(event);
    }
    *out = p;
    *size = 0x10000;
    return 0;
}

int H264Dec::Push(int len, void *buf)
{
    HdMsg m;

    m.type = 0;
    m.buf = buf;
    m.len = len;
    fq_put(&msgq, &m, -1);
    HdThread *t = this;
    t->vt->wake(t);
    return 0;
}

int H264Dec::PushEos()
{
    HdMsg m;

    m.type = 1;
    fq_put(&msgq, &m, -1);
    HdThread *t = this;
    t->vt->wake(t);
    return 0;
}

int H264Dec::Process()
{
    HdMsg m;

    if (!fq_get(&msgq, &m, 0))
        return 0;
    if (m.type == 0) {
        if (dec && !flushing)
            dec->vt->decode(dec, m.len, m.buf);
        if (params[0] != 2)
            pq_put(freeq, &m.buf, -1);
    } else if (m.type == 1) {
        if (dec && !flushing)
            dec->vt->f6(dec);
    } else if (m.type == 2) {
        if (dec)
            dec->vt->f8(dec);
        if (m.done != nv_no_done) {
            NvSignal *g = nv_signal_get();
            g->vt->post(g, m.done);
        }
    }
    return 1;
}

int H264Dec::Signal()
{
    return ev_signal(event);
}

void H264Dec::Nop()
{
}

int H264Dec::F10()
{
    return dec->vt->f10(dec);
}

int H264Dec::F11()
{
    return dec->vt->f11(dec);
}

void h264dec_dtor_t68(char *p) __asm__("FUN_0812b140");
void h264dec_dtor_t68(char *p)
{
    h264dec_dtor(p - 68);
}

void h264dec_dtor_t4(char *p) __asm__("FUN_0812b160");
void h264dec_dtor_t4(char *p)
{
    h264dec_dtor(p - 4);
}

void h264dec_ddtor_t68(char *p) __asm__("FUN_0812b180");
void h264dec_ddtor_t68(char *p)
{
    h264dec_ddtor(p - 68);
}

void h264dec_ddtor_t4(char *p) __asm__("FUN_0812b1a0");
void h264dec_ddtor_t4(char *p)
{
    h264dec_ddtor(p - 4);
}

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

int fq_put(FrameQueue *q, const HdMsg *v, int timeout)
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

int fq_get(FrameQueue *q, HdMsg *v, int timeout)
{
    int was_full;

    if (!sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    mutex_lock(q->mutex);
    *v = q->buf[q->rd];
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

int h264dec_process_t4(char *p) __asm__("FUN_0812b480");
int h264dec_process_t4(char *p)
{
    return ((H264Dec *)(p - 4))->Process();
}

int h264dec_signal_t68(char *p) __asm__("FUN_0812b4a0");
int h264dec_signal_t68(char *p)
{
    return ((H264Dec *)(p - 68))->Signal();
}

void h264dec_nop_t68(char *p) __asm__("FUN_0812b4c0");
void h264dec_nop_t68(char *p)
{
    ((H264Dec *)(p - 68))->Nop();
}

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
    hc_Queue(hc_QListener *l, unsigned n);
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

template <class T> hc_Queue<T>::hc_Queue(hc_QListener *l, unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = l;
    buf = new T[n];
}

template <class T> hc_Queue<T>::~hc_Queue()
{
    if (buf)
        delete[] buf;
}
struct h264_frm {
    int d[4];
    h264_frm() {}
};
struct h264_buf;

template hc_Queue<h264_frm>::hc_Queue(unsigned n);
template hc_Queue<h264_frm>::~hc_Queue();
template hc_Queue<h264_buf *>::hc_Queue(hc_QListener *l, unsigned n);
template hc_Queue<h264_buf *>::~hc_Queue();

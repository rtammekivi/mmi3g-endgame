/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN10dsp_workerD1Ev=FUN_08142d40,_ZN10dsp_workerD0Ev=FUN_08142e00 -lsda=FUN_08142d40=d_0837c47e,FUN_08142e00=d_0837c484 */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" void _ZdlPv(void *p);
struct DspCmd {
    void *d[5];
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

struct DspCmdQueue {
    DspCmd *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

struct RbNode {
    int color;
    RbNode *parent;
    RbNode *left;
    RbNode *right;
    int value;
};

int sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void sem_post(void *s) __asm__("FUN_08165d60");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");
void node_free(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");

void rb_erase(void *t, RbNode *x) __asm__("FUN_08142bc0");
void rb_erase(void *t, RbNode *x)
{
    while (x != 0) {
        rb_erase(t, x->right);
        RbNode *y = x->left;
        node_free(x, sizeof(RbNode));
        x = y;
    }
}

int dsp_cmd_queue_put(DspCmdQueue *q, const DspCmd *v, int timeout) __asm__("FUN_08142c20");
int dsp_cmd_queue_put(DspCmdQueue *q, const DspCmd *v, int timeout)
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

void listener_dtor(void **p) __asm__("FUN_08142d00");
void listener_dtor(void **p)
{
    *p = (void *)0x082b3764;
}

void listener_ddtor(void **p) __asm__("FUN_08142d20");
void listener_ddtor(void **p)
{
    *p = (void *)0x082b3764;
    _ZdlPv(p);
}

inline void *operator new(unsigned, void *p) throw() { return p; }

struct hc_Thread {
    hc_Thread();
    virtual ~hc_Thread();
    int pad[15];
};
__asm__(".set _ZN9hc_ThreadD2Ev, FUN_08167780");
__asm__(".set _ZTV10dsp_worker, 0x082b3718");
__asm__(".set _ZN8hc_QueueI9dsp_ifcmdED1Ev, FUN_08142a80");

struct dsp_ifcmd {
    int type, a, b, c, d;
};

template <class T> struct hc_Queue {
    T *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
    hc_Queue(unsigned n);
    ~hc_Queue();
};

struct dsp_worker : hc_Thread {
    hc_Queue<dsp_ifcmd> queue;
    dsp_worker() : queue(16) {}
};

template <class T> void _dw_new(void *p) { new (p) T(); }
template void _dw_new<dsp_worker>(void *p);

/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
void operator delete[](void *p) throw();

struct CBuffer;
struct CBuffersHeap;

struct CBuffersHeapVt {
    void *d1;
    void *d0;
    void (*notify)(CBuffersHeap *p);
};

struct CNvQueue {
    char d[56];
};

struct CBuffer {
    void *vt;
    char *data;
    unsigned size;
};

struct CNvQueueCallback;

struct CNvQueueCallbackVt {
    void *d1;
    void *d0;
    void (*notify)(CNvQueueCallback *c);
};

struct CNvQueueCallback {
    CNvQueueCallbackVt *vt;
};

struct CBuffersHeap {
    CBuffersHeapVt *vt;
    unsigned esize;
    unsigned count;
    char *buf;
    CNvQueue q;
    int mutex[2];
    CNvQueueCallback *cb;
    int use_new;
    int lock[2];
    unsigned avail;
    int waiting;
};

void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");
void nv_heap_free(char *p) __asm__("FUN_0816ff20");

void cbuffers_heap_notify(CBuffersHeap *p) __asm__("FUN_081070a0");
void cbuffers_heap_notify(CBuffersHeap *p)
{
    p->cb->vt->notify(p->cb);
}

void cbuffers_heap_free(CBuffersHeap *p, CBuffer *b) __asm__("FUN_081070c0");
void cbuffers_heap_free(CBuffersHeap *p, CBuffer *b)
{
    if (p->use_new)
        delete[] b->data;
    else
        nv_heap_free(b->data);
    b->data = 0;
    mutex_lock(p->lock);
    p->avail += b->size;
    int w = p->waiting;
    p->waiting = 0;
    mutex_unlock(p->lock);
    if (w)
        p->vt->notify(p);
}

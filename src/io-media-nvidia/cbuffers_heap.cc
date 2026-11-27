/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct CNvQueue {
    char d[56];
};

struct CNvQueueCallback;

struct CBuffersHeap {
    void *vt;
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

int cbuffers_init(CBuffersHeap *p, unsigned esize) __asm__("FUN_08106380");
int cbuffers_destroy(CBuffersHeap *p) __asm__("FUN_081064e0");

int cbuffers_heap_init(CBuffersHeap *p, unsigned size) __asm__("FUN_08106ec0");
int cbuffers_heap_init(CBuffersHeap *p, unsigned size)
{
    p->avail = size;
    p->waiting = 0;
    return cbuffers_init(p, 0);
}

int cbuffers_heap_destroy(CBuffersHeap *p) __asm__("FUN_08106ee0");
int cbuffers_heap_destroy(CBuffersHeap *p)
{
    return cbuffers_destroy(p);
}

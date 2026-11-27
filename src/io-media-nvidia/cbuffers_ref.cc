/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZN8CBuffersC2Ej=0x08105d00 _ZTV17CBuffersReference=0x082b0ad8 */
struct CBuffer;

struct CNvQueue {
    char d[56];
};

struct CNvQueueCallback;

struct CBuffers {
    CBuffers(unsigned count);
    virtual ~CBuffers();
    virtual void notify();
    virtual void free(CBuffer *b);
    unsigned esize;
    unsigned count;
    char *buf;
    CNvQueue q;
    int mutex[2];
};

struct CBuffersReference : CBuffers {
    CBuffersReference(CNvQueueCallback *cb, unsigned count);
    virtual void notify();
    CNvQueueCallback *cb;
};

int cbuffers_init(CBuffers *p, unsigned esize) __asm__("FUN_08106380");
int cbuffers_destroy(CBuffers *p) __asm__("FUN_081064e0");

CBuffersReference::CBuffersReference(CNvQueueCallback *cb, unsigned count) : CBuffers(count)
{
    this->cb = cb;
}

int cbuffers_reference_init(CBuffersReference *p) __asm__("FUN_08107200");
int cbuffers_reference_init(CBuffersReference *p)
{
    return cbuffers_init(p, 0);
}

int cbuffers_reference_destroy(CBuffersReference *p) __asm__("FUN_08107220");
int cbuffers_reference_destroy(CBuffersReference *p)
{
    return cbuffers_destroy(p);
}

__asm__(".set _ZN8CBuffersC2Ej, FUN_08105d00\n\t.set _ZTV17CBuffersReference, d_082b0ad7 + 1");

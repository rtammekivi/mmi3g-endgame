/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];
extern const char s_expr[] __asm__("s_082b0b80");
extern const char s_fmt[] __asm__("s_082b0b94");
extern const char s_file[] __asm__("s_082b0bb4");

struct CBuffers;
struct CBuffer;

struct CBuffersVt {
    void *d1;
    void *d0;
    int (*alloc)(CBuffers *p, CBuffer *b);
    void (*free)(CBuffers *p, CBuffer *b);
};

struct CRef;
struct CRefVt {
    int (*add_ref)(CRef *r);
    int (*release)(CRef *r);
};
struct CRef {
    CRefVt *vt;
};

struct CNvAutoLock {
    int d[2];
    CNvAutoLock(void *m);
    ~CNvAutoLock();
    void Unlock();
};

struct CNvQueue {
    char d[56];
};

int q_put(CNvQueue *q, CBuffer **b, int t) __asm__("FUN_081079e0");

struct CBuffer {
    void *vt;
    char *data;
    unsigned size;
    char *pos;
    unsigned len;
    long long time;
    long long t2;
    int x36;
    CRef *ref;
    int x44;
    CBuffers *owner;
    int m_uReferenceCount;
    int Release();
};

struct CBuffers {
    CBuffersVt *vt;
    unsigned esize;
    unsigned count;
    char *buf;
    CNvQueue q;
    int mutex[2];
    int Put(CBuffer *e)
    {
        if (e->ref) {
            e->ref->vt->release(e->ref);
            e->ref = 0;
        }
        if (esize == 0 && e->data) {
            vt->free(this, e);
            e->data = 0;
            e->pos = 0;
        }
        if (!q_put(&q, &e, 0))
            return 0x8000000b;
        return 0;
    }
};

__asm__(".set _ZN11CNvAutoLockC1EPv, FUN_08165640");
__asm__(".set _ZN11CNvAutoLockD1Ev, FUN_08165740");
__asm__(".set _ZN11CNvAutoLock6UnlockEv, FUN_081657c0");
__asm__(".global FUN_08106700\n.set FUN_08106700, _ZN7CBuffer7ReleaseEv");

int CBuffer::Release()
{
    CNvAutoLock l(owner->mutex);
    (m_uReferenceCount) || (fprintf(_Stderr, s_fmt, s_file, 139, s_expr) && --*(volatile int *)0);
    int r = --m_uReferenceCount;
    l.Unlock();
    if (r == 0)
        owner->Put(this);
    return r;
}

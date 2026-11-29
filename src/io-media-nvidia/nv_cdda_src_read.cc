/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c __divdi3_i4=0x08045630 __fpscr_values=0x0837a6b4 */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}

extern const char s_assert[] __asm__("s_082af8c4");
extern const char s_m_pt[] __asm__("s_082af904");
extern const char s_nvptr_h[] __asm__("s_082af90c");
extern const char s_not_m_pt[] __asm__("s_082af924");
#define NV_STDERR ((void *)0x08380678)

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    int x4;
    int x8;
    void *data;
    unsigned len;
    long long t0;
    unsigned long long t1;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    T **operator&()
    {
        (!m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x6a, s_not_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
    T *get() { return m_pT; }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvSink;
struct NvSinkVt {
    void *v[3];
    int (*deliver)(NvSink *k, NvBuf *b);
    void *v4;
    void (*done)(NvSink *k);
    void (*fail)(NvSink *k, int err);
};
struct NvSink {
    NvSinkVt *vt;
};

struct NvCdOwner {
    char pad0[8];
    NvSink *sink;
};

struct NvCdPlay {
    unsigned skip;
    unsigned step;
    unsigned count;
    unsigned mult;
};

struct NvCdSrc {
    void *vt;
    char pad4[0x44];
    float speed;
    char pad4c[0x30];
    NvCdOwner o;
    char ev[0x2c];
    NvPtr<NvBuf> ptr;
    unsigned long long size;
    int flags;
    union {
        NvCdPlay play;
    };
    char queue[4];
};

int nv_bq_get(void *q, NvBuf **out) __asm__("FUN_08106bc0");
void nv_src_notify(NvCdSrc *s, int x) __asm__("FUN_080f77a0");
int nv_cd_seek(void *e, unsigned long long pos) __asm__("FUN_0819dc60");
int nv_cd_tell(void *e, unsigned long long *pos) __asm__("FUN_0819dc80");
int nv_cd_read(void *e, unsigned long long len, void *buf, unsigned long long *got) __asm__("FUN_0819dce0");

bool nv_cd_src_read(NvCdSrc *s) __asm__("FUN_080f4240");
bool nv_cd_src_read(NvCdSrc *s)
{
    bool ret;
    int r;
    if (s->ptr.get()) {
        r = s->o.sink->vt->deliver(s->o.sink, s->ptr.get());
        if (r == (int)0x80000012) {
            ret = false;
            goto out;
        }
        if (NV_FAILED(r)) {
            s->o.sink->vt->fail(s->o.sink, r);
            nv_src_notify(s, 0);
            s->ptr.release();
            ret = true;
            goto out;
        }
        s->ptr.release();
    }
    r = nv_bq_get(s->queue, &s->ptr);
    if (r == (int)0x80000012) {
        ret = false;
        goto out;
    }
    if (__builtin_expect(NV_FAILED(r), 1)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    unsigned long long pos;
    long long v;
    unsigned n;
    r = nv_cd_tell(s->ev, &pos);
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    if (s->play.skip != 0) {
        if (s->speed > 0.0) {
            pos += s->play.skip * 0x930;
        } else {
            if (pos < s->play.skip * 0x930) {
                s->o.sink->vt->done(s->o.sink);
                nv_src_notify(s, 0);
                s->ptr.release();
                ret = true;
                goto out;
            }
            pos -= s->play.skip * 0x930;
        }
        s->play.skip = 0;
        r = nv_cd_seek(s->ev, pos);
        if (NV_FAILED(r)) {
            s->o.sink->vt->fail(s->o.sink, r);
            nv_src_notify(s, 0);
            s->ptr.release();
            ret = true;
            goto out;
        }
    }
    if (--s->play.count == 0) {
        s->play.skip = s->play.step;
        s->play.count = s->play.mult;
    }
    v = pos >> 2;
    s->ptr->t0 = v * 90000 / 44100;
    s->ptr->t1 = pos;
    n = s->size - pos;
    if (n > 0x930) {
        n = 0x930;
    } else if (n == 0) {
        s->o.sink->vt->done(s->o.sink);
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    unsigned long long got;
    r = nv_cd_read(s->ev, n, s->ptr->data, &got);
    if (r == (int)0x8000001c && got == 0) {
        s->o.sink->vt->done(s->o.sink);
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    if (__builtin_expect(NV_FAILED(r) && r != (int)0x8000001c, 1)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    s->ptr->len = got;
    ret = true;
out:
    return ret;
}

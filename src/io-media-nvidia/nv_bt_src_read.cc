/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c fread=0x08045894 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
int fprintf(void *f, const char *fmt, ...);
unsigned fread(void *buf, unsigned size, unsigned n, void *fp);
int read(int fd, void *buf, unsigned n);
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime);
int *__get_errno_ptr(void) __attribute__((__const__));
}

void nv_bt_trace_tcf(void) __asm__("FUN_080f63a0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_assert[] __asm__("s_082afb04");
extern const char s_bt_read_failed[] __asm__("s_082afd8c");
extern const char s_bt_stopped[] __asm__("s_082afdb8");
extern const char s_m_pt[] __asm__("s_082afde0");
extern const char s_nvptr_h[] __asm__("s_082afde8");
extern const char s_not_m_pt[] __asm__("s_082afe00");
#define NV_STDERR ((void *)0x08380678)

static inline nv_trace *nv_trace_get()
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_bt_trace_tcf);
    }
    return &nv_trace_obj;
}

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
    long long t1;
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

struct NvBtOwner {
    char pad0[8];
    NvSink *sink;
};

struct NvFile {
    void *fp;
    int read(void *buf, unsigned size, unsigned *n)
    {
        if (!fp)
            return 0x8000000a;
        *n = fread(buf, 1, size, fp);
        return 0;
    }
};

struct NvBtSrc {
    void *vt;
    char pad4[0x78];
    NvBtOwner o;
    NvFile file;
    NvPtr<NvBuf> ptr;
    char pad90[4];
    int fmt;
    char pad98[0xa8 - 0x98];
    char queue[4];
};

static int nv_bt_read_timed(NvBtSrc *s, void *buf, unsigned *n)
{
    int ev[4] = { 5, 0, 0, 0 };
    unsigned long long ns;
    int r;
    if (!s->file.fp)
        return 0x8000000a;
    if (s->fmt & 0x200) {
        ns = (unsigned long long)((unsigned)s->fmt >> 16) * 1000000;
        TimerTimeout(0, 0x50, ev, &ns, 0);
    }
    r = read(((int *)s->file.fp)[1], buf, 0x200);
    if (r != -1) {
        s->fmt |= 0x200;
        *n = r;
        return 0;
    }
    r = *__get_errno_ptr();
    if (r == 16) {
        *n = 0;
        return 0;
    }
    if ((r == 4 || r == 260) && (s->fmt & 0x200)) {
        s->fmt &= ~0x200;
        return 0x80000014;
    }
    return 0x8000001f;
}

int nv_bq_get(void *q, NvBuf **out) __asm__("FUN_08106bc0");
void nv_src_notify(NvBtSrc *s, int x) __asm__("FUN_080f77a0");

bool nv_bt_src_read(NvBtSrc *s) __asm__("FUN_080f5d20");
bool nv_bt_src_read(NvBtSrc *s)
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
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    s->ptr->t1 = 0;
    s->ptr->len = 0;
    if (s->fmt & 0x100) {
        r = nv_bt_read_timed(s, s->ptr->data, &s->ptr->len);
        if (r == (int)0x80000014) {
            nv_trace_print(nv_trace_get(), 1, "TIMOUT during read data from bluetooth device\n");
            s->o.sink->vt->done(s->o.sink);
            nv_src_notify(s, 0);
            s->ptr.release();
            ret = true;
            goto out;
        }
        if (NV_FAILED(r)) {
            nv_trace_print(nv_trace_get(), 1, s_bt_read_failed);
            s->o.sink->vt->fail(s->o.sink, r);
            nv_src_notify(s, 0);
            s->ptr.release();
            ret = true;
            goto out;
        }
        if (s->ptr->len != 0) {
            ret = true;
            goto out;
        }
        nv_trace_print(nv_trace_get(), 3, s_bt_stopped);
        s->ptr.release();
        s->o.sink->vt->done(s->o.sink);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    r = s->file.read(s->ptr->data, 0x10000, &s->ptr->len);
    fprintf(NV_STDERR, "a2dp_dbg bt read r=%x len=%u\n", r, s->ptr->len);
    if (__builtin_expect(NV_FAILED(r), 1)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_read_failed);
        s->ptr.release();
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    if (s->ptr->len != 0) {
        ret = true;
        goto out;
    }
    nv_trace_print(nv_trace_get(), 3, s_bt_stopped);
    s->ptr.release();
    s->o.sink->vt->done(s->o.sink);
    nv_src_notify(s, 0);
    ret = true;
out:
    return ret;
}

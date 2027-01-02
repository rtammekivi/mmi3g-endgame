/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c read=0x08045714 devctl=0x08045690 __get_errno_ptr=0x08045684 */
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
int read(int fd, void *buf, unsigned n);
int devctl(int fd, int dcmd, void *data, unsigned nbytes, int *info);
int *__get_errno_ptr(void);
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

struct NvStdio {
    unsigned mode;
    int handle;
};

static void *volatile bt_stop_src;

struct NvFile {
    NvStdio *fp;
    int read(void *src, void *buf, unsigned size, unsigned *n)
    {
        if (!fp)
            return 0x8000000a;
        unsigned got = 0;
        while (got < size) {
            if (bt_stop_src == src)
                break;
            int k = ::read(fp->handle, (char *)buf + got, size - got);
            if (k < 0) {
                if (*__get_errno_ptr() == 4 && bt_stop_src != src)
                    continue;
                break;
            }
            if (k == 0)
                break;
            got += (unsigned)k;
        }
        *n = got;
        return 0;
    }
};

struct NvBtSrc {
    void *vt;
    char pad4[0x78];
    NvBtOwner o;
    NvFile file;
    NvPtr<NvBuf> ptr;
    char pad90[0x98 - 0x90];
    int codec;
    char pad9c[0xa8 - 0x9c];
    char queue[4];
};

int nv_bq_get(void *q, NvBuf **out) __asm__("FUN_08106bc0");
void nv_src_notify(NvBtSrc *s, int x) __asm__("FUN_080f77a0");
extern "C" int nv_bt_latm_read(void *src, void *fp, unsigned char *buf, unsigned cap, unsigned *len);
extern "C" int nv_bt_pcm_read(void *src, void *fp, unsigned char *buf, unsigned cap, unsigned *len);
extern "C" int nv_bt_sbc_read(void *src, void *fp, unsigned char *buf, unsigned *len);
extern "C" int a2dp_count_rd(const unsigned char *data, unsigned len, int codec);
extern "C" void a2dp_read_begin(void);
extern "C" void a2dp_cushion_abort(void);
extern "C" void iom_dbg_line(const char *line, int len);

extern "C" void nv_bt_src_stop_begin(void *dev)
{
    NvBtSrc *s = (NvBtSrc *)dev;
    if (!dev || bt_stop_src == dev)
        return;
    bt_stop_src = dev;
    __asm__ volatile("" ::: "memory");
    a2dp_cushion_abort();
    if (s->file.fp && s->file.fp->handle >= 0) {
        iom_dbg_line("bt src stop read\n", 17);
        devctl(s->file.fp->handle, 0x5fc, 0, 0, 0);
    }
}

extern "C" void nv_bt_src_start_begin(void *dev)
{
    NvBtSrc *s = (NvBtSrc *)dev;
    if (bt_stop_src == dev)
        bt_stop_src = 0;
    __asm__ volatile("" ::: "memory");
    if (s && s->file.fp && s->file.fp->handle >= 0)
        devctl(s->file.fp->handle, 0x5fd, 0, 0, 0);
}

extern "C" int nv_bt_src_stopping(void *dev)
{
    return bt_stop_src == dev;
}

extern "C" void nv_bt_src_clear_stop(void *dev)
{
    if (bt_stop_src == dev)
        bt_stop_src = 0;
}

bool nv_bt_src_read(NvBtSrc *s) __asm__("FUN_080f5d20");
bool nv_bt_src_read(NvBtSrc *s)
{
    bool ret;
    int r;
    if (bt_stop_src == s) {
        s->ptr.release();
        return false;
    }
    if (s->ptr.get()) {
        r = s->o.sink->vt->deliver(s->o.sink, s->ptr.get());
        if (r == (int)0x80000012) {
            ret = false;
            return ret;
        }
        if (NV_FAILED(r)) {
            s->o.sink->vt->fail(s->o.sink, r);
            nv_src_notify(s, 0);
            s->ptr.release();
            ret = true;
            return ret;
        }
        s->ptr.release();
    }
    r = nv_bq_get(s->queue, &s->ptr);
    if (r == (int)0x80000012) {
        ret = false;
        return ret;
    }
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        return ret;
    }
    s->ptr->t0 = 0;
    s->ptr->t1 = 0;
    s->ptr->len = 0;
    a2dp_read_begin();
    if (s->codec == 32)
        r = nv_bt_latm_read(s, s->file.fp, (unsigned char *)s->ptr->data, 0x10000, &s->ptr->len);
    else if (s->codec == 36)
        r = nv_bt_sbc_read(s, s->file.fp, (unsigned char *)s->ptr->data, &s->ptr->len);
    else if (s->codec == 31)
        r = nv_bt_pcm_read(s, s->file.fp, (unsigned char *)s->ptr->data, 0x2000, &s->ptr->len);
    else
        r = s->file.read(s, s->ptr->data, 0x2000, &s->ptr->len);
    if (bt_stop_src == s) {
        s->ptr.release();
        return false;
    }
    if (__builtin_expect(NV_FAILED(r), 1)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_read_failed);
        iom_dbg_line("bt src read failed\n", 19);
        s->ptr.release();
        nv_src_notify(s, 0);
        ret = true;
        return ret;
    }
    if (s->ptr->len != 0) {
        if (a2dp_count_rd((const unsigned char *)s->ptr->data, s->ptr->len, s->codec) || bt_stop_src == s) {
            s->ptr.release();
            if (bt_stop_src == s)
                return false;
        }
        ret = true;
        return ret;
    }
    nv_trace_print(nv_trace_get(), 3, s_bt_stopped);
    iom_dbg_line("bt src end of stream\n", 21);
    s->ptr.release();
    s->o.sink->vt->done(s->o.sink);
    nv_src_notify(s, 0);
    ret = true;
    return ret;
}

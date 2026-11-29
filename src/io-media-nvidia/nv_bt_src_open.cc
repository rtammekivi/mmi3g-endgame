/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fopen=0x08045930 fclose=0x08045990 _ZNSs4_Rep11_S_terminalE=0x08380540 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void *fopen(const char *name, const char *mode);
extern "C" int fclose(void *fp);
extern "C" char *getenv(const char *name);
extern "C" int atoi(const char *s);
void nv_bt_trace_tcf(void) __asm__("FUN_080f63a0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_bt_no_buffers[] __asm__("s_082afd14");
extern const char s_bt_mode[] __asm__("s_082afd38");
extern const char s_bt_no_device[] __asm__("s_082afd3c");
extern const char s_bt_bad_format[] __asm__("s_082afd64");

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

struct NvStr {
    struct Rep {
        static const char terminal __asm__("_ZNSs4_Rep11_S_terminalE");
        unsigned len;
        unsigned cap;
        int ref;
    };
    char *p;
    char *data() const { return p; }
    Rep *rep() const { return &((reinterpret_cast<Rep *>(data()))[-1]); }
    unsigned size() const { return rep()->len; }
    const char *c_str() const
    {
        unsigned n = size();
        data()[n] = Rep::terminal;
        return data();
    }
};

struct NvFile {
    void *fp;
    int open(const char *n, const char *mode)
    {
        if (fp) {
            fclose(fp);
            fp = 0;
        }
        fp = fopen(n, mode);
        return fp ? 0 : 0x8000000a;
    }
};

struct NvBtSrc {
    void *vt;
    char pad4[0x84];
    NvFile file;
    int x8c;
    NvStr name;
    int fmt;
    int codec;
    int chans;
    int bits;
    int rate;
    char queue[4];
};

struct NvBtPair {
    long long a;
    int c;
    int d;
};

struct NvBtInfo {
    int codec;
    int x4;
    int x8;
    int chans;
    int rate;
    int bits;
    int pad[8];
    int valid;
};

int nv_bt_src_setup(NvBtSrc *s, void *arg) __asm__("FUN_080f5400");
int nv_queue_init(void *q, int size) __asm__("FUN_08106b80");

int nv_bt_src_open(NvBtSrc *s, void *arg, int fmt) __asm__("FUN_080f5a80");
int nv_bt_src_open(NvBtSrc *s, void *arg, int fmt)
{
    if (__builtin_expect(fmt != 40, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_bad_format);
        return 0x80000018;
    }
    if (nv_bt_src_setup(s, arg) < 0)
        return 0x80000018;
    s->fmt = fmt;
    int r = nv_queue_init(s->queue, 0x10000);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_buffers);
        return r;
    }
    const char *name = s->name.c_str();
    unsigned len = s->name.size();
    char path[1040];
    if (len > 1 && len < sizeof path && name[len - 1] == '/') {
        const char *e = getenv("NV_BT_READ_TIMEOUT");
        int ms = e ? atoi(e) : 200;
        if (ms < 0 || ms > 0x7fff)
            ms = 200;
        for (unsigned i = 0; i < len - 1; i++)
            path[i] = name[i];
        path[len - 1] = 0;
        name = path;
        s->fmt = fmt | 0x100 | ms << 16;
    }
    r = s->file.open(name, s_bt_mode);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_device);
        return r;
    }
    return 0;
}

int nv_bt_src_get_pair(NvBtSrc *s, NvBtPair *p) __asm__("FUN_080f5ca0");
int nv_bt_src_get_pair(NvBtSrc *s, NvBtPair *p)
{
    p->a = 0;
    p->c = 0;
    p->d = 0;
    return 0;
}

int nv_bt_src_one(NvBtSrc *s) __asm__("FUN_080f5cc0");
int nv_bt_src_one(NvBtSrc *s)
{
    return 1;
}

int nv_bt_src_get_info(NvBtSrc *s, NvBtInfo *i) __asm__("FUN_080f5ce0");
int nv_bt_src_get_info(NvBtSrc *s, NvBtInfo *i)
{
    i->codec = s->codec;
    i->x8 = 0;
    i->bits = s->bits;
    i->chans = s->chans;
    i->rate = s->rate;
    i->valid = 1;
    return 0;
}

int nv_bt_src_unsupported(NvBtSrc *s) __asm__("FUN_080f5d00");
int nv_bt_src_unsupported(NvBtSrc *s)
{
    return (int)0x8000000a;
}

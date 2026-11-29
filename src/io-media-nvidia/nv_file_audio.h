extern "C" {
void *memcpy(void *d, const void *s, unsigned int n);
unsigned int strlen(const char *s);
int fprintf(void *f, const char *fmt, ...);
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nvcap_trace_tcf(void) __asm__("FUN_080cee80");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

static inline struct nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        struct nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nvcap_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

extern const char s_fa_assert[] __asm__("s_082a97dc");
extern const char s_fa_nvptr_h[] __asm__("s_082a9838");
extern const char s_fa_m_pt[] __asm__("s_082a98c4");

#define NV_STDERR ((void *)0x08380678)

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_fa_assert, s_fa_nvptr_h, 0x85, s_fa_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    T *get() { return m_pT; }
};

struct NvFaNotify {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Notify(int id, int what);
};

struct NvFaScope {
    NvFaNotify *n;
    int what;
    int id;
    NvFaScope(NvFaNotify *nn, int i, int w)
    {
        what = 9;
        id = i;
        n = nn;
        if (n && id != -1)
            n->Notify(id, w);
    }
    ~NvFaScope()
    {
        if (n && id != -1)
            n->Notify(id, what);
    }
};

struct NvFaClock {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual long long Time();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int Stop();
    virtual int Start(long long t, long long preroll);
    virtual int SetRate(float speed);
    virtual int GetRate(float *speed);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int Attach(void *cb);
    virtual int Detach(void *cb);
};

struct NvFaInfo {
    long long duration;
    int seekable;
    int x12;
};

struct NvFileAudio;
struct NvFileAudioVt {
    void *v0[10];
    int (*play_stop)(NvFileAudio *f);
};

struct NvFaDemux {
    int a;
    int type;
    void *dev;
};

struct NvFaConf;
struct NvFaEnc {
    char pad[40];
    int Open(void *cb, NvFaClock *clock) __asm__("FUN_080e04a0");
    int Flush() __asm__("FUN_080e0520");
    int SetConf(void *conf) __asm__("FUN_080e05e0");
    int Start(NvFaConf *conf) __asm__("FUN_080e0620");
};

struct NvFaConf {
    int x0;
    int x4;
    int x8;
    int channels;
    int rate;
    char pad20[76];
    NvFaConf();
};

struct NvFaStr {
    char *p;
    NvFaStr &assign(const char *s, unsigned int n) __asm__("_ZNSs6assignEPKcj");
};

struct NvFileAudio {
    NvFileAudioVt *vt;
    void *vt4;
    void *x8;
    void *vt12;
    void *vt16;
    void *vt20;
    int running;
    long long pts;
    long long start;
    union {
        float speed;
        int ispeed;
    };
    union {
        float saved;
        int isaved;
    };
    union {
        void *sink;
        int isink;
    };
    NvPtr<NvFaClock> clock;
    NvFaDemux demux;
    NvFaEnc enc;
    NvFaConf conf;
    union {
        int started;
        float fstarted;
    };
    NvFaStr next;
    int next_arg;
    NvFaNotify *notify;
    union {
        int id;
        NvFaNotify *pid;
    };
};

int nv_demux_attach(NvFaDemux *d, void *cb) __asm__("FUN_08105920");
int nv_demux_detach(NvFaDemux *d) __asm__("FUN_08105940");
int nv_demux_open(NvFaDemux *d, const char *url, int type) __asm__("FUN_08105980");
int nv_demux_info(NvFaDemux *d, NvFaInfo *i) __asm__("FUN_081059e0");
int nv_demux_start(NvFaDemux *d) __asm__("FUN_08105a20");
int nv_demux_stop(NvFaDemux *d) __asm__("FUN_08105aa0");
int nv_demux_seek(NvFaDemux *d, long long t, long long *start, long long stop) __asm__("FUN_08105b60");
int nv_demux_speed(NvFaDemux *d, long long start, float speed) __asm__("FUN_08105ba0");
int nv_demux_conf(NvFaDemux *d, NvFaConf *c) __asm__("FUN_08105c20");


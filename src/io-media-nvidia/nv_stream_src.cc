/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZNSs6assignEPKcj=0x08044fe8 _ZNSs4_Rep11_S_terminalE=0x08380540 strlen=0x08045d20 */
extern "C" unsigned strlen(const char *s);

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
    NvStr &assign(const char *s, unsigned n) __asm__("_ZNSs6assignEPKcj");
    NvStr &assign(const char *s) { return assign(s, strlen(s)); }
    const char *c_str() const
    {
        unsigned n = size();
        data()[n] = Rep::terminal;
        return data();
    }
};

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvSrcInfo {
    int size;
    int x4;
    int x8;
    int a;
    int c;
    int b;
    int pad[8];
    int valid;
};

struct NvSrcCfg {
    char pad0[16];
    int a;
    int b;
    int c;
};

struct NvSrcOwner {
    char pad0[8];
    void *owner;
};

struct NvSrc {
    void *vt;
    char pad4[0x78];
    NvSrcOwner o;
    char dev[0x20];
    char ev[0x14];
    NvSrcCfg cfg;
};

struct NvSrcN {
    void *vt;
    char pad4[0x84];
    char dev[0x20];
    char ev[0x18];
    void *ptr;
    NvStr name;
    int mode;
    char pad[0xc];
    char queue[4];
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_set(void *e, int a, int b) __asm__("FUN_0819bca0");
int nv_dev_attach(void *d, void *e) __asm__("FUN_081986c0");
int nv_dev_close(void *d) __asm__("FUN_081986e0");
int nv_dev_open_name(void *d, const char *s) __asm__("FUN_08198700");
int nv_queue_init(void *q, int size) __asm__("FUN_08106b80");
int nv_queue_destroy(void *q) __asm__("FUN_08106ba0");

int nv_src_open(NvSrc *s, void *owner) __asm__("FUN_080e3920");
int nv_src_open(NvSrc *s, void *owner)
{
    s->o.owner = owner;
    int r = nv_ev_init(s->ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_dev_attach(s->dev, s->ev);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->ev);
        return r;
    }
    return 0;
}

int nv_src_close(NvSrcN *s) __asm__("FUN_080e39a0");
int nv_src_close(NvSrcN *s)
{
    nv_queue_destroy(s->queue);
    nv_dev_close(s->dev);
    nv_ev_destroy(s->ev);
    return 0;
}

int nv_src_open_name(NvSrcN *s, const char *name, int mode) __asm__("FUN_080e39e0");
int nv_src_open_name(NvSrcN *s, const char *name, int mode)
{
    s->mode = mode;
    s->name.assign(name);
    int r = nv_queue_init(s->queue, 0x800);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_dev_open_name(s->dev, s->name.c_str());
    if (NV_FAILED(r))
        return r;
    nv_ev_set(s->ev, 0, 0);
    return 0;
}

struct NvPair {
    long long a;
    int c;
    int d;
};

int nv_src_get_pair(NvSrc *s, NvPair *p) __asm__("FUN_080e3aa0");
int nv_src_get_pair(NvSrc *s, NvPair *p)
{
    p->a = 0;
    p->c = 0;
    p->d = 0;
    return 0;
}

int nv_src_one(NvSrc *s) __asm__("FUN_080e3ac0");
int nv_src_one(NvSrc *s)
{
    return 1;
}

int nv_src_get_info(NvSrc *s, NvSrcInfo *i) __asm__("FUN_080e3ae0");
int nv_src_get_info(NvSrc *s, NvSrcInfo *i)
{
    i->size = 36;
    i->x8 = 0;
    i->b = s->cfg.b;
    i->a = s->cfg.a;
    i->c = s->cfg.c;
    i->valid = 1;
    return 0;
}

int nv_src_unsupported(NvSrc *s) __asm__("FUN_080e3b20");
int nv_src_unsupported(NvSrc *s)
{
    return (int)0x8000000a;
}

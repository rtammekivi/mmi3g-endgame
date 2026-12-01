/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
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
void nv_codec_trace_tcf(void) __asm__("FUN_0818f6c0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_close_without_open[] __asm__("s_082b8e9c");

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
        atexit(nv_codec_trace_tcf);
    }
    return &nv_trace_obj;
}

struct nv_obj {
    virtual void v0();
    virtual void release();
    virtual void v2();
    virtual int f3();
    virtual int notify(int id, int what);
    virtual int f5();
    virtual int f6();
    virtual int f7();
};

struct nv_notifier {
    char pad[48];
    nv_obj *obj;
    int id;
};

struct nv_str_rep {
    unsigned int len;
    unsigned int cap;
    int ref;
};

struct nv_str {
    char *p;
    nv_str_rep *rep() const { return &((nv_str_rep *)p)[-1]; }
    unsigned int size() const { return rep()->len; }
};

struct nv_codec {
    char pad0[0x77c];
    union {
        nv_notifier ntf;
        struct {
            char pad77c[36];
            nv_str name;
            void *res;
            nv_obj *dev;
        };
    };
};

int nv_codec_close_base(nv_codec *self) __asm__("FUN_080df620");
int nv_res_free(void *p) __asm__("FUN_08143700");

static inline void nv_codec_notify(nv_codec *self, int what)
{
    nv_notifier *n = &self->ntf;
    if (n->obj && n->id != -1)
        n->obj->notify(n->id, what);
}

int nv_codec_close(nv_codec *self) __asm__("FUN_0818f320");
int nv_codec_close(nv_codec *self)
{
    nv_codec_notify(self, 2);
    if (self->dev) {
        self->dev->f5();
        self->dev->f3();
        if (self->dev)
            self->dev->release();
        self->dev = 0;
    } else {
        unsigned int len = self->name.size();
        if (len)
            nv_trace_print(nv_trace_get(), 1, s_close_without_open);
    }
    if (self->res)
        nv_res_free(self->res);
    return nv_codec_close_base(self);
}

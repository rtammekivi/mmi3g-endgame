/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZdaPv=0x08045984 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);
void nv_codec_trace_tcf(void) __asm__("FUN_080d3d00");
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_unsupported_res[] __asm__("s_082aa9e4");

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
    virtual int release();
    virtual void v2();
    virtual int f3();
    virtual int notify(int id, int what);
    virtual int f5();
    virtual int f6();
    virtual int f7();
};

struct nv_notifier {
    char pad[16];
    nv_obj *obj;
    int id;
};

struct nv_codec {
    char pad0[0x97c];
    union {
        nv_notifier ntf;
        struct {
            char pad97c[12];
            nv_obj *dev;
        };
    };
};

struct nv_fmt {
    char pad0[0x448];
    unsigned int w;
    unsigned int h;
};

int nv_codec_start_base(nv_codec *self) __asm__("FUN_080dd8c0");
int nv_codec_stop_base(nv_codec *self) __asm__("FUN_080dd8e0");
int nv_codec_open_base(nv_codec *self, nv_fmt *f) __asm__("FUN_080ddc00");
int nv_codec_x_base(nv_codec *self, void *a) __asm__("FUN_080de1c0");

static inline void nv_codec_notify(nv_codec *self, int what)
{
    nv_notifier *n = &self->ntf;
    if (n->obj && n->id != -1)
        n->obj->notify(n->id, what);
}

int nv_codec_start(nv_codec *self) __asm__("FUN_080d3ae0");
int nv_codec_start(nv_codec *self)
{
    nv_codec_notify(self, 3);
    if (self->dev) {
        int r = self->dev->f7();
        if (r < 0)
            return r;
    }
    return nv_codec_start_base(self);
}

int nv_codec_stop(nv_codec *self) __asm__("FUN_080d3b40");
int nv_codec_stop(nv_codec *self)
{
    nv_codec_notify(self, 4);
    if (self->dev) {
        int r = self->dev->f6();
        if (r < 0)
            return r;
    }
    return nv_codec_stop_base(self);
}

int nv_codec_open(nv_codec *self, nv_fmt *f) __asm__("FUN_080d3ba0");
int nv_codec_open(nv_codec *self, nv_fmt *f)
{
    nv_codec_notify(self, 5);
    int r = nv_codec_open_base(self, f);
    if (r >= 0) {
        if (f->w > 0x2d0 || f->h > 0x240) {
            nv_trace_print(nv_trace_get(), 1, s_unsupported_res);
            r = 0x8000000a;
        }
    }
    return r;
}

int nv_codec_check(nv_codec *self, void *a) __asm__("FUN_080d3c80");
int nv_codec_check(nv_codec *self, void *a)
{
    nv_codec_notify(self, 6);
    return a ? 0 : 0x8000000e;
}

int nv_codec_x(nv_codec *self, void *a) __asm__("FUN_080d3cc0");
int nv_codec_x(nv_codec *self, void *a)
{
    nv_codec_notify(self, 0);
    return nv_codec_x_base(self, a);
}

void nv_codec_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_codec_mutex_tcf(void) __asm__("FUN_080d3d40");
void nv_codec_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

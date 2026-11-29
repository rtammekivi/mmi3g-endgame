/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void dsp_codec_trace_tcf(void) __asm__("FUN_08144880");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(dsp_codec_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_loading[] __asm__("s_082b39c4");
extern const char s_attach_failed[] __asm__("s_082b39e0");
extern const char s_buffer_size[] __asm__("s_082b3a0c");
extern const char s_start_failed[] __asm__("s_082b3a2c");
extern const char s_init_failed[] __asm__("s_082b3a48");
extern const char s_load_failed[] __asm__("s_082b3a64");

struct DspHandle {
    char pad[24];
    unsigned int size;
};

struct DspAvsync;
struct DspAvsyncVt {
    void *v[21];
    int (*attach)(DspAvsync *a, DspHandle *h);
};
struct DspAvsync {
    DspAvsyncVt *vt;
};

struct DspCodec;
struct DspCodecVt {
    void *v[3];
    int (*unload)(DspCodec *c);
};
struct DspCodec {
    DspCodecVt *vt;
    int open;
    int x8;
    int x12;
    int dev;
    DspHandle *h;
    int id;
    DspAvsync *avsync;
};

int dsp_codec_on_error(void *c, int level, int code) __asm__("FUN_081440c0");
int dsp_codec_load(int dev, const char *name, DspHandle **h, int (*cb)(void *, int, int), void *arg) __asm__("FUN_08145da0");
int dsp_codec_init(int dev, DspHandle *h, int cfg) __asm__("FUN_08145f40");
int dsp_codec_start(int dev, DspHandle *h) __asm__("FUN_08146c40");
void *dsp_usage_get0(void) __asm__("FUN_080b0900");
int dsp_codec_id(const char *name) __asm__("FUN_081448e0");
int dsp_usage_acquire(void *u, int id) __asm__("FUN_080b0660");

int dsp_decoder_load(DspCodec *c, const char *name, int cfg, DspAvsync *avsync) __asm__("FUN_08144160");
int dsp_decoder_load(DspCodec *c, const char *name, int cfg, DspAvsync *avsync)
{
    if (__builtin_expect(c->open != 0, 0))
        return 0x8000000a;
    nv_trace_nop(nv_trace_get(), 3, s_loading, name, cfg);
    if (__builtin_expect(dsp_codec_load(c->dev, name, &c->h, dsp_codec_on_error, 0), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_load_failed);
        return 0x8000000a;
    }
    if (__builtin_expect(dsp_codec_init(c->dev, c->h, cfg), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_init_failed);
        c->vt->unload(c);
        return 0x8000000a;
    }
    if (__builtin_expect(dsp_codec_start(c->dev, c->h), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_start_failed);
        c->vt->unload(c);
        return 0x8000000a;
    }
    void *u = dsp_usage_get0();
    if (u) {
        c->id = dsp_codec_id(name);
        dsp_usage_acquire(u, c->id);
    }
    c->avsync = avsync;
    if (avsync) {
        int r = avsync->vt->attach(avsync, c->h);
        if (__builtin_expect(r < 0, 1)) {
            nv_trace_print(nv_trace_get(), 1, s_attach_failed);
            c->vt->unload(c);
            return r;
        }
    }
    c->open = 1;
    nv_trace_nop(nv_trace_get(), 3, s_buffer_size, c->h->size);
    return 0;
}

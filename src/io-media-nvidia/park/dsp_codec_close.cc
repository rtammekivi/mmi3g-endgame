/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 atexit=0x08045b1c strcmp=0x08045a50 */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);
extern "C" int strcmp(const char *a, const char *b);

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

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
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

extern const char s_uninit_failed[] __asm__("s_082b3a80");
extern const char s_unload_failed[] __asm__("s_082b3a9c");
extern const char s_detach_failed[] __asm__("s_082b3ab8");
extern const char s_size_mismatch[] __asm__("s_082b3ae4");
extern const char s_mp2v[] __asm__("s_082b3b30");
extern const char s_mpg4[] __asm__("s_082b3b38");
extern const char s_pcm[] __asm__("s_082b3b40");
extern const char s_mp3dec[] __asm__("s_082b3b44");
extern const char s_mp3enc[] __asm__("s_082b3b4c");
extern const char s_ac3dec[] __asm__("s_082b3b54");
extern const char s_wmadec[] __asm__("s_082b3b5c");
extern const char s_wmvdec[] __asm__("s_082b3b64");
extern const char s_div3[] __asm__("s_082b3b6c");
extern const char s_dtsdec[] __asm__("s_082b3b74");
extern const char s_aacdec[] __asm__("s_082b3b7c");

struct DspAvsync;
struct DspAvsyncVt {
    void *v[22];
    int (*detach)(DspAvsync *a, void *h);
};
struct DspAvsync {
    DspAvsyncVt *vt;
};

struct DspHandle {
    char pad[20];
    unsigned short cfg_size;
};

struct DspCodec {
    void *vptr;
    int open;
    int x8;
    int x12;
    int dev;
    DspHandle *h;
    int x24;
    DspAvsync *avsync;
};

int dsp_codec_uninit(int dev, DspHandle *h) __asm__("FUN_08146da0");
int dsp_codec_unload(int dev, DspHandle **h) __asm__("FUN_081468a0");
int dsp_codec_config(int dev, DspHandle *h, void *buf, int size) __asm__("FUN_08146100");
int dsp_codec_cmd_d40(int dev, DspHandle *h) __asm__("FUN_08146d40");
int dsp_codec_cmd_7c0(int dev, DspHandle *h) __asm__("FUN_081467c0");
int dsp_codec_cmd_ce0(int dev, DspHandle *h) __asm__("FUN_08146ce0");
void *dsp_usage_get0(void) __asm__("FUN_080b0900");
void dsp_usage_release(void *u, int id) __asm__("FUN_080b07a0");

int dsp_codec_close(DspCodec *c) __asm__("FUN_08144500");
int dsp_codec_close(DspCodec *c)
{
    if (__builtin_expect(c->open == 0, 0))
        return 0x8000000a;
    int r = 0;
    c->open = 0;
    if (c->avsync) {
        r = c->avsync->vt->detach(c->avsync, c->h);
        if (r < 0)
            nv_trace_print(nv_trace_get(), 1, s_detach_failed);
    }
    if (dsp_codec_uninit(c->dev, c->h)) {
        nv_trace_print(nv_trace_get(), 1, s_uninit_failed);
        r = 0x8000000a;
    }
    if (dsp_codec_unload(c->dev, &c->h)) {
        nv_trace_print(nv_trace_get(), 1, s_unload_failed);
        r = 0x8000000a;
    }
    void *u = dsp_usage_get0();
    if (u)
        dsp_usage_release(u, c->x24);
    return r;
}

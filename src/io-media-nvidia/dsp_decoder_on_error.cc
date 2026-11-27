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

extern const char s_on_dsp_error[] __asm__("s_082b398c");

struct DspCodec;

int dsp_codec_on_error(DspCodec *c, int level, int code) __asm__("FUN_081440c0");
int dsp_codec_on_error(DspCodec *c, int level, int code)
{
    nv_trace_print(nv_trace_get(), 1, s_on_dsp_error, level, code);
    return 0;
}

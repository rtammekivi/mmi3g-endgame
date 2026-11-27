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
void dsp_mixer_trace_tcf(void) __asm__("FUN_08145660");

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
        atexit(dsp_mixer_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_gain[] __asm__("s_082b3c18");
extern const char s_gain_failed[] __asm__("s_082b3c34");
extern const char s_max_delay[] __asm__("s_082b3c48");
extern const char s_max_delay_failed[] __asm__("s_082b3c68");

struct DspMixer {
    int ready;
    int x4;
    int x8;
    int dev;
    int client;
};

int nv_mixer_gain(int dev, int client, int a, int b) __asm__("FUN_081470c0");
int nv_mixer_max_delay(int dev, int client, int a) __asm__("FUN_08147100");

int dsp_mixer_gain_set(DspMixer *m, int a, int b) __asm__("FUN_08144e80");
int dsp_mixer_gain_set(DspMixer *m, int a, int b)
{
    nv_trace_nop(nv_trace_get(), 3, s_gain);
    if (__builtin_expect(m->ready == 0, 0))
        return 0x8000000a;
    if (__builtin_expect(nv_mixer_gain(m->dev, m->client, a, b), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_gain_failed);
        return 0x8000000a;
    }
    return 0;
}

int dsp_mixer_max_delay_set(DspMixer *m, int a) __asm__("FUN_08144fa0");
int dsp_mixer_max_delay_set(DspMixer *m, int a)
{
    nv_trace_nop(nv_trace_get(), 3, s_max_delay);
    if (__builtin_expect(m->ready == 0, 0))
        return 0x8000000a;
    if (__builtin_expect(nv_mixer_max_delay(m->dev, m->client, a), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_max_delay_failed);
        return 0x8000000a;
    }
    return 0;
}

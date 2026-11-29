/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);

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

static inline nv_trace *nv_trace_get(nv_trace *t, char *g)
{
    if (__builtin_expect(*g == 0, 0)) {
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        char *p = (char *)_Znaj(0x2000);
        *g = 1;
        t->buf = p;
        atexit(dsp_mixer_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline nv_trace *nv_trace_get2(nv_trace *t, char *g)
{
    if (__builtin_expect(*g == 0, 0)) {
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        *g = 1;
        atexit(dsp_mixer_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_delay[] __asm__("s_082b3c84");
extern const char s_delay_failed[] __asm__("s_082b3ca0");
extern const char s_outconf[] __asm__("s_082b3cb8");
extern const char s_outconf_failed[] __asm__("s_082b3ce0");
extern const char s_dtcp[] __asm__("s_082b3d04");
extern const char s_dtcp_failed[] __asm__("s_082b3d20");
extern const char s_sad[] __asm__("s_082b3d34");
extern const char s_sad_failed[] __asm__("s_082b3d54");
extern const char s_route[] __asm__("s_082b3d70");
extern const char s_route_failed[] __asm__("s_082b3d8c");

int nv_mixer_delay(int a, int b, int c, int d) __asm__("FUN_08147160");
int nv_mixer_outconf(int a, int b, int c, int d) __asm__("FUN_081471e0");
int nv_mixer_dtcp(int a, int b, int c, bool d) __asm__("FUN_081471a0");
int nv_mixer_sad(int a, int b, int c, bool d) __asm__("FUN_08147220");
int nv_mixer_route(int a, int b, int c, int d) __asm__("FUN_08146f60");

struct DspMixer {
    int ready;
    int x4;
    int x8;
    int dev;
    int client;
};

int dsp_mixer_dtcp_set(DspMixer *m, int a, bool b) __asm__("FUN_08145300");
int dsp_mixer_dtcp_set(DspMixer *m, int a, bool b)
{
    char *g = &nv_trace_guard;
    nv_trace *t = &nv_trace_obj;
    __asm__("" : "+r"(a), "+r"(b), "+r"(m) : "r"(g));
    nv_trace_get(t, g);
    __asm__("" : "+r"(t));
    nv_trace_nop(&nv_trace_obj, 3, s_dtcp);
    if (__builtin_expect(m->ready == 0, 0))
        return 0x8000000a;
    if (__builtin_expect(nv_mixer_dtcp(m->dev, m->client, a, !__builtin_expect(b == 0, 0)), 0)) {
        nv_trace_print(nv_trace_get2(t, g), 1, s_dtcp_failed);
        return 0x8000000a;
    }
    return 0;
}

int dsp_mixer_sad_set(DspMixer *m, int a, bool b) __asm__("FUN_08145420");
int dsp_mixer_sad_set(DspMixer *m, int a, bool b)
{
    char *g = &nv_trace_guard;
    nv_trace *t = &nv_trace_obj;
    __asm__("" : "+r"(a), "+r"(b), "+r"(m) : "r"(g));
    nv_trace_get(t, g);
    __asm__("" : "+r"(t));
    nv_trace_nop(&nv_trace_obj, 3, s_sad);
    if (__builtin_expect(m->ready == 0, 0))
        return 0x8000000a;
    if (__builtin_expect(nv_mixer_sad(m->dev, m->client, a, !__builtin_expect(b == 0, 0)), 0)) {
        nv_trace_print(nv_trace_get2(t, g), 1, s_sad_failed);
        return 0x8000000a;
    }
    return 0;
}


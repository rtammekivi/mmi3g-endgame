/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZN8CNvMutexD1Ev=0x08165400 */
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

extern const char s_load[] __asm__("s_082b3ba4");
extern const char s_load_failed[] __asm__("s_082b3bc0");
extern const char s_unload[] __asm__("s_082b3bdc");
extern const char s_unload_failed[] __asm__("s_082b3bf8");

struct CNvMutex {
    ~CNvMutex();
    int d[2];
};

struct DspMixer {
    ~DspMixer();
    int ready;
    CNvMutex mutex;
    int dev;
    int client;
};

int nv_mixer_load(int dev, int *client) __asm__("FUN_08146e00");
int nv_mixer_unload(int dev, int *client) __asm__("FUN_08147260");
void *dsp_usage_get0(void) __asm__("FUN_080b0900");
int dsp_usage_acquire(void *u, int id) __asm__("FUN_080b0660");
int dsp_usage_release(void *u, int id) __asm__("FUN_080b07a0");

int dsp_mixer_load(DspMixer *m) __asm__("FUN_08144c00");
int dsp_mixer_load(DspMixer *m)
{
    nv_trace_nop(nv_trace_get(), 3, s_load);
    if (__builtin_expect(m->ready != 0, 0))
        return 0x8000000a;
    if (__builtin_expect(nv_mixer_load(m->dev, &m->client), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_load_failed);
        return 0x8000000a;
    }
    m->ready = 1;
    void *u = dsp_usage_get0();
    if (u)
        dsp_usage_acquire(u, 20);
    return 0;
}

int dsp_mixer_unload(DspMixer *m) __asm__("FUN_08144d40");
int dsp_mixer_unload(DspMixer *const m)
{
    nv_trace_nop(nv_trace_get(), 3, s_unload);
    if (__builtin_expect(m->ready == 0, 0))
        return 0x8000000a;
    m->ready = 0;
    if (__builtin_expect(nv_mixer_unload(m->dev, &m->client), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_unload_failed);
        return 0x8000000a;
    }
    void *u = dsp_usage_get0();
    if (u)
        dsp_usage_release(u, 20);
    return 0;
}

__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");

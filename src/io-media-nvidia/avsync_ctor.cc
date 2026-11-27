/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct gs_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gs_trace gs_trace_obj __asm__("d_083807ac");
extern char gs_trace_guard __asm__("d_0838079c");

void gs_trace_print(gs_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void gs_trace_tcf(void) __asm__("FUN_082267e0");

static inline gs_trace *gs_trace_get(void)
{
    if (__builtin_expect(gs_trace_guard == 0, 0)) {
        gs_trace *t = &gs_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        gs_trace_guard = 1;
        atexit(gs_trace_tcf);
    }
    return &gs_trace_obj;
}

extern const char gs_s_destroy[] __asm__("s_082bc3dc");

int dsp_boot_state(void *d) __asm__("FUN_08143900");
int nvTiAVSyncDestroyClock(void *ctx, void *clock) __asm__("FUN_08226d00");

struct gs_avsync {
    void *ctx;
    void *clock;

    gs_avsync(void *boot);
    void Close() __asm__("FUN_08225fe0");
};

gs_avsync::gs_avsync(void *boot) : ctx((void *)dsp_boot_state(boot)), clock(0)
{
}

void gs_avsync::Close()
{
    if (clock) {
        if (nvTiAVSyncDestroyClock(ctx, clock))
            gs_trace_print(gs_trace_get(), 1, gs_s_destroy);
        clock = 0;
    }
}

__asm__(".set FUN_08225fc0, _ZN9gs_avsyncC1EPv");

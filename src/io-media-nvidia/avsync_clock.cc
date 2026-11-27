/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct gt_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gt_trace gt_trace_obj __asm__("d_083807ac");
extern char gt_trace_guard __asm__("d_0838079c");

void gt_trace_print(gt_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void gt_trace_tcf(void) __asm__("FUN_082267e0");

static inline gt_trace *gt_trace_get(void)
{
    if (__builtin_expect(gt_trace_guard == 0, 0)) {
        gt_trace *t = &gt_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        gt_trace_guard = 1;
        atexit(gt_trace_tcf);
    }
    return &gt_trace_obj;
}

extern const char gt_s_destroy[] __asm__("s_082bc3dc");
extern const char gt_s_attach[] __asm__("s_082bc3fc");
extern const char gt_s_create[] __asm__("s_082bc41c");
extern const char gt_s_detach[] __asm__("s_082bc43c");
extern const char gt_s_start[] __asm__("s_082bc45c");
extern const char gt_s_set_speed[] __asm__("s_082bc474");
extern const char gt_s_get_speed[] __asm__("s_082bc490");
extern const char gt_s_set_clock[] __asm__("s_082bc4ac");
extern const char gt_s_get_clock[] __asm__("s_082bc4c8");
extern const char gt_s_abort[] __asm__("s_082bc4e4");

int nvTiAVSyncCreateClock(void *ctx, void **clock) __asm__("FUN_08226840");
int nvTiAVSyncAttachCodec(void *ctx, void *clock, void *codec) __asm__("FUN_08226980");
int nvTiAVSyncDetachCodec(void *ctx, void *clock, void *codec) __asm__("FUN_082269e0");
int nvTiAVSyncStart(void *ctx, void *clock) __asm__("FUN_08226a80");
int nvTiAVSyncSetSpeed(void *ctx, void *clock) __asm__("FUN_08226b40");
int nvTiAVSyncGetSpeed(void *ctx, void *clock, void *speed) __asm__("FUN_08226c00");
int nvTiAVSyncSetClock(void *ctx, void *clock, long long t) __asm__("FUN_08226c20");
int nvTiAVSyncGetClock(void *ctx, void *clock, long long *t) __asm__("FUN_08226c40");
int nvTiAVSyncAbort(void *ctx, void *clock) __asm__("FUN_08226ca0");
int nvTiAVSyncDestroyClock(void *ctx, void *clock) __asm__("FUN_08226d00");

struct gt_avsync {
    void *ctx;
    void *clock;

    void Destroy() __asm__("FUN_082260a0");
    int Attach(void *codec) __asm__("FUN_08226160");
    int Detach(void *codec) __asm__("FUN_082262a0");
    int Start() __asm__("FUN_08226360");
    int SetSpeed() __asm__("FUN_08226420");
    int GetSpeed(void *speed) __asm__("FUN_082264e0");
    int SetClock(long long t) __asm__("FUN_082265a0");
    int GetClock(long long *t) __asm__("FUN_08226660");
    int Abort() __asm__("FUN_08226720");
};

void gt_avsync::Destroy()
{
    if (clock) {
        if (nvTiAVSyncDestroyClock(ctx, clock))
            gt_trace_print(gt_trace_get(), 1, gt_s_destroy);
        clock = 0;
    }
}

int gt_avsync::Attach(void *codec)
{
    if (!codec)
        return 0x8000000e;
    if (!clock) {
        if (__builtin_expect(nvTiAVSyncCreateClock(ctx, &clock) != 0, 0)) {
            gt_trace_print(gt_trace_get(), 1, gt_s_create);
            return 0x8000000a;
        }
    }
    if (__builtin_expect(nvTiAVSyncAttachCodec(ctx, clock, codec) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_attach);
        return 0x8000000a;
    }
    return 0;
}

int gt_avsync::Detach(void *codec)
{
    if (!codec)
        return 0x8000000e;
    if (__builtin_expect(!clock, 0))
        return 0x8000000a;
    if (__builtin_expect(nvTiAVSyncDetachCodec(ctx, clock, codec) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_detach);
        return 0x8000000a;
    }
    return 0;
}

int gt_avsync::Start()
{
    if (__builtin_expect(!clock, 0))
        return 0x8000000a;
    if (__builtin_expect(nvTiAVSyncStart(ctx, clock) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_start);
        return 0x8000000a;
    }
    return 0;
}

int gt_avsync::SetSpeed()
{
    if (__builtin_expect(!clock, 0))
        return 0x8000000a;
    if (__builtin_expect(nvTiAVSyncSetSpeed(ctx, clock) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_set_speed);
        return 0x8000000a;
    }
    return 0;
}

int gt_avsync::GetSpeed(void *speed)
{
    if (__builtin_expect(!clock, 0))
        return 0x8000000a;
    if (__builtin_expect(nvTiAVSyncGetSpeed(ctx, clock, speed) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_get_speed);
        return 0x8000000a;
    }
    return 0;
}

int gt_avsync::SetClock(long long t)
{
    if (__builtin_expect(!clock, 0))
        return 0x8000000a;
    if (__builtin_expect(nvTiAVSyncSetClock(ctx, clock, t) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_set_clock);
        return 0x8000000a;
    }
    return 0;
}

int gt_avsync::GetClock(long long *t)
{
    if (__builtin_expect(!clock, 0))
        return 0x8000000a;
    if (__builtin_expect(nvTiAVSyncGetClock(ctx, clock, t) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_get_clock);
        return 0x8000000a;
    }
    return 0;
}

int gt_avsync::Abort()
{
    if (__builtin_expect(!clock, 0))
        return 0x8000000a;
    if (__builtin_expect(nvTiAVSyncAbort(ctx, clock) != 0, 0)) {
        gt_trace_print(gt_trace_get(), 1, gt_s_abort);
        return 0x8000000a;
    }
    return 0;
}

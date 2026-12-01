#pragma interface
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
void dsp_boot_trace_tcf(void) __asm__("FUN_08143940");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
extern const char s_not_shutdown[] __asm__("s_082b3824");

inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(dsp_boot_trace_tcf);
    }
    return &nv_trace_obj;
}

inline nv_trace *nv_trace_get_new(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        unsigned n = 0x2000;
        __asm__ ("" : "+r" (n));
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = n;
        t->buf = (char *)_Znaj(n);
        nv_trace_guard = 1;
        atexit(dsp_boot_trace_tcf);
    }
    return &nv_trace_obj;
}

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

inline void *operator new(unsigned, void *p) { return p; }

struct CDspBoot;
extern char dsp_boot_guard __asm__("d_0838212c");
extern CDspBoot dsp_boot_inst __asm__("d_08382134");
void dsp_boot_start(void) __asm__("FUN_081439a0");

struct CDspBoot {
    CNvMutex m_mutex;
    int m_running;
    int m_state;
    CDspBoot() : m_running(0), m_state(0) { Init(); }
    ~CDspBoot()
    {
        Deinit();
        if (m_running)
            nv_trace_print(nv_trace_get(), 1, s_not_shutdown);
    }
    static CDspBoot *Instance()
    {
        if (!dsp_boot_guard) {
            new (&dsp_boot_inst) CDspBoot;
            dsp_boot_guard = 1;
            atexit(dsp_boot_start);
        }
        return &dsp_boot_inst;
    }
    int Init();
    int Deinit();
};

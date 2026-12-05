/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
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

void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void hc_trace_tcf(void) __asm__("FUN_0824ae00");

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
        atexit(hc_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_exiting[] __asm__("s_082bf480");

struct NvNetFileCacheCmdBlock {
    int cmd;
    void *event;
};

struct hc_Queue {
    int d[12];
};

int hc_queue_get(hc_Queue *q, NvNetFileCacheCmdBlock *v, int timeout) __asm__("FUN_0824b580");
int hc_event_signal(void *e) __asm__("FUN_08165a80");

class CNvFileReadCacheAsync {
public:
    virtual void v0();
    char pad[60];
    hc_Queue m_queue;
    int (CNvFileReadCacheAsync::*m_handlers[2])(NvNetFileCacheCmdBlock *m);
    int ThreadFunc();
};

extern "C" int FUN_0824aca0(CNvFileReadCacheAsync *) __attribute__((alias("_ZN21CNvFileReadCacheAsync10ThreadFuncEv")));

int CNvFileReadCacheAsync::ThreadFunc()
{
    NvNetFileCacheCmdBlock m;
    m.event = 0;
    m.cmd = 0;
    for (;;) {
        hc_queue_get(&m_queue, &m, -1);
        if (m.cmd > 1)
            return 0;
        NvNetFileCacheCmdBlock &c = m;
        int r = (this->*m_handlers[c.cmd])(&m);
        if (m.event)
            hc_event_signal(m.event);
        if (r)
            break;
    }
    nv_trace_nop(nv_trace_get(), 3, s_exiting);
    return 0;
}

/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
void nv_src_cmd_trace_tcf(void) __asm__("FUN_080f7a60");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_no_file_queue[] __asm__("s_082aff98");

static inline nv_trace *nv_trace_get()
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_src_cmd_trace_tcf);
    }
    return &nv_trace_obj;
}

struct NvSignal;
struct NvSignalVt {
    void *v[7];
    int (*post)(NvSignal *s, void *done);
};
struct NvSignal {
    NvSignalVt *vt;
};

struct NvSrcCmd {
    int cmd;
    int x4;
    int *result;
    void *done;
};

struct NvCmdSrc;
struct NvCmdSrcVt {
    void *v[17];
    int (*f17)(NvCmdSrc *s);
    int (*f18)(NvCmdSrc *s);
};

struct NvCmdQueue {
    int x[12];
};

struct NvCmdSrc {
    NvCmdSrcVt *vt;
    char pad4[0x44];
    float speed;
    int state;
    NvCmdQueue queue;
};

int nv_src_send(NvCmdSrc *s, NvSrcCmd *c) __asm__("FUN_080f7860");
int nv_src_exec(NvCmdSrc *s, NvSrcCmd *c) __asm__("FUN_080f79a0");
int fq_get(NvCmdQueue *q, NvSrcCmd *v, int timeout) __asm__("FUN_080f7f00");
NvSignal *nv_signal_get(void) __asm__("FUN_08162ee0");
int nv_src_c1c0(void *p) __asm__("FUN_081681c0");

int nv_src_start(NvCmdSrc *s) __asm__("FUN_080f75a0");
int nv_src_start(NvCmdSrc *s)
{
    NvSrcCmd c;
    c.cmd = 0;
    return nv_src_send(s, &c);
}

int nv_src_queue_file(NvCmdSrc *s) __asm__("FUN_080f75c0");
int nv_src_queue_file(NvCmdSrc *s)
{
    nv_trace_print(nv_trace_get(), 1, s_no_file_queue);
    return 0x8000000c;
}

int nv_src_stop(NvCmdSrc *s) __asm__("FUN_080f7660");
int nv_src_stop(NvCmdSrc *s)
{
    NvSrcCmd c;
    c.cmd = 1;
    return nv_src_send(s, &c);
}

int nv_src_f7680(NvCmdSrc *s) __asm__("FUN_080f7680");
int nv_src_f7680(NvCmdSrc *s)
{
    s->vt->f17(s);
    return 0;
}

int nv_src_f76a0(NvCmdSrc *s) __asm__("FUN_080f76a0");
int nv_src_f76a0(NvCmdSrc *s)
{
    s->vt->f17(s);
    return 0;
}

int nv_src_set_speed(NvCmdSrc *s, float speed) __asm__("FUN_080f76c0");
int nv_src_set_speed(NvCmdSrc *s, float speed)
{
    if (speed == 1.0)
        if (__builtin_expect(speed == 0.0, 0)) {
            s->speed = speed;
            return 0;
        }
    return 0x8000000a;
}

int nv_src_f7720(NvCmdSrc *s) __asm__("FUN_080f7720");
int nv_src_f7720(NvCmdSrc *s)
{
    return nv_src_c1c0((char *)s + 8);
}

int nv_src_f7740(NvCmdSrc *s) __asm__("FUN_080f7740");
int nv_src_f7740(NvCmdSrc *s)
{
    return 0;
}

int nv_src_f7760(NvCmdSrc *s) __asm__("FUN_080f7760");
int nv_src_f7760(NvCmdSrc *s)
{
    return 0;
}

int nv_src_get_state(NvCmdSrc *s) __asm__("FUN_080f7780");
int nv_src_get_state(NvCmdSrc *s)
{
    return s->state;
}

int nv_src_notify(NvCmdSrc *s, int x) __asm__("FUN_080f77a0");
int nv_src_notify(NvCmdSrc *s, int x)
{
    s->state = x;
    return s->vt->f17(s);
}

int nv_src_process(NvCmdSrc *s) __asm__("FUN_080f77c0");
int nv_src_process(NvCmdSrc *s)
{
    NvSrcCmd c;
    if (fq_get(&s->queue, &c, 0)) {
        *c.result = nv_src_exec(s, &c);
        NvSignal *g = nv_signal_get();
        g->vt->post(g, c.done);
        return 1;
    }
    if (s->state == 1)
        return s->vt->f18(s);
    return 0;
}

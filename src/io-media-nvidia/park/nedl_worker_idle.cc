/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void *memset(void *d, int c, unsigned int n);
}
using std::memcpy;
using std::memset;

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
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }
struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};
static inline nv_trace *nv_trace_get()
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_capture_failed[] __asm__("s_082a59e8");
extern const char s_no_buffer[] __asm__("s_082a5a14");

struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct vip_lock {
    int d[2];
    vip_lock(void *m);
    ~vip_lock();
};
__asm__(".set _ZN8vip_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8vip_lockD1Ev, FUN_08165740");

struct cnt_lock {
    int d[2];
    cnt_lock(void *m);
    ~cnt_lock();
};
__asm__(".set _ZN8cnt_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8cnt_lockD1Ev, FUN_08165740");

struct nedl_clock;
struct nedl_clock_vt {
    void *x[4];
    int (*set)(nedl_clock *c, int id, int z);
};
struct nedl_clock {
    nedl_clock_vt *vt;
};

struct nedl_sink;
struct nedl_sink_vt {
    void *x[12];
    int (*frame)(nedl_sink *s, int n, int m);
};
struct nedl_sink {
    nedl_sink_vt *vt;
};

struct nedl_sched {
    int mutex[2];
    int pending;
    void *done;
    void *dst;
    unsigned *len;
    nedl_clock *clk;
    int clk_id;
    int x32;
    nedl_sink *sink;
    int sent;
};

struct nedl_worker {
    char pad0[0x70];
    void *nedl;
    void *vip;
    char pad78[0xb4 - 0x78];
    float rate;
    int padb8;
    void *queue;
    void *sem;
    int id[10];
    int padec;
    int frames;
    int mutex[2];
    nedl_sched sched;
};

int nv_sem_get(void *p, int *v, int t) __asm__("FUN_080a1fa0");
int nv_sem_count(void *p)  throw() __asm__("FUN_080a1f60");
int nv_sem_unget(void *p, int *v, int t) __asm__("FUN_080a2540");
int nv_queue_put(void *q, int *v, int t) __asm__("FUN_080a2160");
int nvma_vip_read(void *vip, int surf, unsigned long long timeout, unsigned long long *ts, void *dst,
                  unsigned int len) __asm__("FUN_08156420");
int nv_get_error(void) __asm__("FUN_08150aa0");
int nv_parse_id(nedl_worker *self, int *a, int *b, int *c) __asm__("FUN_080a0400");
void nedl_signal(void *sync) __asm__("FUN_08165a80");
int nedl_send_wait(void *self, nedl_msg *m) __asm__("FUN_080984c0");

static inline void nedl_count_frame(nedl_worker *self)
{
    cnt_lock l(self->mutex);
    self->frames++;
}

static inline bool NV_FAILED(int r) { return r < 0; }

struct nv_zq { nedl_clock *c; int i; };
int nedl_worker_idle(nedl_worker *self) __asm__("FUN_0809fba0");
int nedl_worker_idle(nedl_worker *self)
{
    int v = 0;
    int ok;
    int r = 0;
    nedl_sched *s = &self->sched;
    if (s->clk && s->clk_id != -1)
        s->clk->vt->set(s->clk, s->clk_id, 2);
    if (nv_sem_get(self->sem, &v, 10)) {
        { nv_zq *z = (nv_zq *)self->id; z[0] = nv_zq(); z[1] = nv_zq(); z[2] = nv_zq(); z[3] = nv_zq(); z[4] = nv_zq(); }
        void *dst = self->id;
        unsigned len = sizeof self->id;
        s = &self->sched;
        if (s->clk && s->clk_id != -1)
            s->clk->vt->set(s->clk, s->clk_id, 1);
        unsigned long long ts;
        {
            vip_lock l(&self->sched);
            if (self->sched.pending) {
                dst = self->sched.dst;
                len = self->rate == 25.0f ? *(const unsigned *)0x082a5aa4 : *(const unsigned *)0x082a5aa8;
            }
            ok = nvma_vip_read(self->vip, v, 10000000, &ts, dst, len);
            if (self->sched.pending) {
                self->sched.pending = 0;
                memcpy(dst, self->id, sizeof self->id);
                nedl_signal(self->sched.done);
                self->sched.done = 0;
                *self->sched.len = len;
            }
        }
        s = &self->sched;
        if (s->clk && s->clk_id != -1)
            s->clk->vt->set(s->clk, s->clk_id, 3);
        if (!ok) {
            int err = nv_get_error();
            if (err == 1002)
                ;
            else {
                nv_trace_print(nv_trace_get(), 1, s_capture_failed, err, (int)ts);
                r = 0x8000000a;
            }
            nv_sem_unget(self->sem, &v, -1);
        } else {
            int a = 0, b = 0, c = 9999;
            if (NV_FAILED(nv_parse_id(self, &a, &b, &c))) {
                b = -1;
                a = -1;
            }
            if (nv_sem_count(self->sem) == 0) {
                nv_sem_unget(self->sem, &v, -1);
                nedl_count_frame(self);
            } else {
                nv_queue_put(self->queue, &v, -1);
                nedl_msg m;
                m.arg[2] = 0;
                m.result = 0;
                m.arg[1] = a;
                m.arg[0] = v;
                m.sync = 0;
                m.arg[3] = b;
                m.cmd = 36;
                nedl_send_wait(self->nedl, &m);
                self->sched.sent++;
            }
            self->sched.sink->vt->frame(self->sched.sink, self->frames, self->sched.sent);
        }
    } else {
        nv_trace_print(nv_trace_get(), 1, s_no_buffer, nv_sem_count(self->queue));
    }
    return r;
}

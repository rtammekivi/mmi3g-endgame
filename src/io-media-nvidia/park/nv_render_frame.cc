/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c __movstr_i4_odd=0x0804527c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" {
int atexit(void (*fn)(void));
void *memcpy(void *d, const void *s, unsigned int n);
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const long long nv_time_invalid __asm__("d_082a6a18");
extern const char s_menu_cb_null[] __asm__("s_082a58d8");
extern const char s_spu_update_failed[] __asm__("s_082a5904");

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

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

struct rf_lock {
    int d[2];
    rf_lock(void *m);
    ~rf_lock();
};
__asm__(".set _ZN7rf_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7rf_lockD1Ev, FUN_08165740");

struct rf_msg {
    int type;
    int x4;
    int surf;
    int x12;
    long long t;
    long long x24;
    int x32;
    long long x36;
    char pad44[76 - 44];
    int x76;
    int x80;
};

struct rf_queue {
    char pad[0x30];
    int last_d;
    int pad34;
    int x38;
    int active;
    int get(rf_msg *m) __asm__("FUN_080a3120");
    int drop() __asm__("FUN_080a2080");
};

struct rf_clock;
struct rf_clock_vt {
    void *pad[6];
    long long (*time)(rf_clock *c);
};
struct rf_clock {
    rf_clock_vt *vt;
};

struct rf_notify;
struct rf_notify_vt {
    void (*notify)(rf_notify *n) throw();
};
struct rf_notify {
    rf_notify_vt *vt;
};

struct rf_cap {
    char pad0[0x214];
    int lines;
    int pitch;
    void *buf;
    char pad220[0x228 - 0x220];
    int dirty;
    int surf;
    char pad230[0x244 - 0x230];
    int spu;
    char pad248[0x2bc - 0x248];
    int fill_surf;
    char pad2c0[0x30c - 0x2c0];
    int x30c;
    char pad310[0x394 - 0x310];
    char reset[0x4bc - 0x394];
    rf_queue queue;
    int on;
    long long last;
    int pad508_[2];
    unsigned long count;
    void *obj;
    void *(*get_data)(void *obj, long long t);
    void (*done)(void *obj);
    void (*skip)(void *obj, long long t);
    int (*menu)(void *obj, long long t, int *a, int *b);
    int running;
    rf_clock *clock;
    int clear;
    char pad534[0x53c - 0x534];
    unsigned int late;
    rf_notify *ntf;
    void set_dirty() { dirty = 1; }
};

static inline int NV_FAILED(int r) { return r < 0; }

int nv_surf_pitch(rf_cap *self, int a) throw() __asm__("FUN_0809e240");
int nv_surf_lines(rf_cap *self, int a) throw() __asm__("FUN_0809e3a0");
int nv_surf_fill(int s, int a, int b, void *c, int d) __asm__("FUN_08149f40");
int nedl_reset_a(void *p, int v) throw() __asm__("FUN_080a0b20");

int nv_render_frame(rf_cap *self, long long ts, int d) __asm__("FUN_0809da20");

int nv_render_frame(rf_cap *self, long long ts, int d)
{
    rf_msg m;
    int a, b;
    m.x76 = 0;
    m.x80 = 0;
    m.type = 0;
    rf_lock l((char *)self + 0x508);
    if (self->dirty && self->on) {
        if (ts != 0xffffffffLL && ts > self->last && ++self->count > 15) {
            self->dirty = 0;
            self->on = 0;
        }
    }
    if (self->queue.get(&m) || self->queue.active) {
        if (self->obj && self->menu) {
            if (self->menu(self->obj, m.t, &a, &b))
                self->queue.x38 = a != b;
        }
        int show = 0;
        if (!self->queue.x38 || self->queue.active
            || (ts >= m.t && ts != 0xffffffffLL && self->queue.last_d != d && d != -1))
            show = 1;
        if (self->clock) {
          if (!show) {
            long long now = self->clock->vt->time(self->clock);
            if (d == -1 || self->queue.last_d != d)
                self->late = 0;
            else
                self->late++;
            if (self->late > 25) {
                if (now - m.x36 > 315000)
                    show = 1;
            } else if (now - m.x36 > 8100000) {
                show = 1;
            }
          }
        }
        if (show) {
            rf_msg n;
            n.x76 = 0;
            n.x80 = 0;
            n.type = 0;
            void *data = 0;
            unsigned int k;
            self->late = 0;
            self->queue.drop();
            if (self->queue.active) {
                self->on = 0;
            } else {
                k = 1;
                for (;;) {
                    if (!self->queue.get(&n))
                        break;
                    if (n.t > ts && n.t > m.t)
                        break;
                    if (ts == 0xffffffffLL)
                        break;
                    if (self->obj && self->skip)
                        self->skip(self->obj, m.t);
                    m = n;
                    self->queue.drop();
                    if (k++ > 5)
                        break;
                }
                self->surf = m.surf;
                self->last = m.x24;
                if (m.x24 != nv_time_invalid)
                    self->on = 1;
                else
                    self->on = 0;
            }
            if (self->obj && self->get_data)
                data = self->get_data(self->obj, m.t);
            if (data) {
                self->count = 0;
                if (self->spu) {
                    int r = nv_surf_fill(self->fill_surf, 0, nv_surf_pitch(self, self->surf), data,
                                         self->lines * nv_surf_lines(self, self->surf));
                    int t = b;
                    self->set_dirty();
                    bool neg = NV_FAILED(t);
                    if (neg) {
                        if (self->ntf)
                            self->ntf->vt->notify(self->ntf);
                        else
                            nv_trace_print(nv_trace_get(), 1, s_menu_cb_null);
                    }
                    if (neg && self->x30c) {
                        self->x30c = 0;
                        nedl_reset_a(self->reset, 1);
                    }
                    if (!r)
                        nv_trace_print(nv_trace_get(), 1, s_spu_update_failed);
                } else {
                    memcpy(self->buf, data, self->lines * self->pitch);
                    self->clear = 1;
                }
                if (self->done)
                    self->done(self->obj);
            }
        }
    }
    if (d != -1)
        self->queue.last_d = d;
    return 0;
}

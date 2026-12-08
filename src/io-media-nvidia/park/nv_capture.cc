/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __udivdi3_i4=0x08045bac */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct nv_sobj;
struct nv_sobj_vt {
    void *pad0;
    int (*release)(nv_sobj *o);
    long long (*time)(nv_sobj *o);
    void *pad3;
    int (*notify)(nv_sobj *o, int id, int what);
};
struct nv_sobj {
    nv_sobj_vt *vt;
};

struct nedl_notifier {
    char pad[48];
    nv_sobj *obj;
    int id;
};

struct nv_stats {
    long long start;
    long long elapsed;
    long long frames;
    long long dropped;
    long long vip_frames;
    long long x28;
    long long x30;
    int pending;
};

struct nv_cfg {
    int x0;
    nv_stats *stats;
    int x8;
    int x12;
    int x16;
};

struct nv_vport {
    int en;
    int std;
    int force;
};

struct nv_vcfg {
    int x0;
    nv_vport port;
    int idx;
};

typedef int __attribute__((may_alias)) ia;
typedef void *vp;
typedef char ca;
struct nv_mode {
    ia a;
    int b;
    int c;
    int d;
    int e;
};

struct nv_vstd {
    int x0;
    int x4;
    int pad[10];
    int x48;
    int x52;
};

struct nv_disp;
struct nv_disp_vt {
    void *pad[11];
    int (*set_mode)(nv_disp *d, nv_mode *m);
};
struct nv_disp {
    nv_disp_vt *vt;
};

struct nv_cap {
    char pad0[0x20c];
    nv_sobj *clock;
    void *vip;
    int lines;
    int pad218;
    int color;
    int pad220[2];
    int dirty;
    int surf;
    char pad230[0x2a0 - 0x230];
    void *port_buf;
    char bufs[0x14];
    int vip_arg;
    int fill_surf;
    char pad2c0[0x310 - 0x2c0];
    char sem[0x374 - 0x310];
    nv_sobj *sink;
    char pad378[0x394 - 0x378];
    char reset[0x3b0 - 0x394];
    union {
        nv_stats st;
        struct {
            char pad[12];
            nedl_notifier ntf;
        } n;
    } u;
    char cfgs[0x494 - 0x3f4];
    nv_vstd *std;
    char pad498[0x510 - 0x498];
    int x510;
    char pad514[0x528 - 0x514];
    int running;
    int pad52c;
    int clear;
    int released;
    int x538;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_pal[] __asm__("d_082a5838");
extern const char s_ntsc[] __asm__("s_082a583c");
extern const char s_reconfigure[] __asm__("s_082a5844");
extern const char s_start_capture[] __asm__("s_082a586c");
extern const char s_start_failed[] __asm__("s_082a5894");
extern const char s_stop_failed[] __asm__("s_082a57ec");

int nv_port_stop(nv_cap *self) __asm__("FUN_0809b820");
int nv_port_free(void *p) __asm__("FUN_08151fa0");
int nv_port_setup(nv_cap *self) __asm__("FUN_0809b1a0");
int nv_port_alloc(nv_cap *self) __asm__("FUN_0809b4a0");
nv_disp *nv_display_get(nv_cap *self) __asm__("FUN_0816cae0");
int nv_cfg_set(void *p) __asm__("FUN_080a2d20");
int nedl_reset_a(void *p, int v) __asm__("FUN_080a0b20");
int nv_stop_all(nv_cap *self) __asm__("FUN_0809d420");
void nedl_free_bufs(nv_cap *self) __asm__("FUN_0809bf80");
int nv_vip_start(void *dev, int a, void *b) __asm__("FUN_0809f900");
int nv_vip_stop(void *dev) __asm__("FUN_0809f940");
int nv_surf_pitch(nv_cap *self, int a) __asm__("FUN_0809e240");
int nv_surf_lines(nv_cap *self, int a) __asm__("FUN_0809e3a0");
int nv_surf_fill(int s, int a, int b, int c, int d) __asm__("FUN_08149f40");
int nedl_reset_b(nv_cap *self) __asm__("FUN_0809d280");
unsigned long long __udivdi3(unsigned long long a, unsigned long long b) __asm__("__udivdi3_i4");
int nv_sem_count(void *p) __asm__("FUN_080a1f60");
long long nv_vip_frames(void *dev) __asm__("FUN_0809fa00");
int nv_render_frame(nv_cap *self, int a, int b, int c) __asm__("FUN_0809da20");
int nv_sem_get(void *p, int *v, int t) __asm__("FUN_080a1fa0");
int nv_frame_done(nv_cap *self, int v, int f) __asm__("FUN_0809d4c0");

int nv_vip_reconfigure(nv_cap *self) __asm__("FUN_0809c9c0");
int nv_set_display_mode(nv_cap *self) __asm__("FUN_0809cb60");
int nv_set_video_cfg(nv_cap *self, nv_vcfg *p) __asm__("FUN_0809cbc0");
int nv_capture_start(nv_cap *self, nedl_msg *m) __asm__("FUN_0809cc60");
int nv_capture_stop(nv_cap *self, nedl_msg *m) __asm__("FUN_0809ce60");
int nv_capture_stats(nv_cap *self, nv_cfg *p) __asm__("FUN_0809cfa0");
int nv_capture_frame(nv_cap *self, nv_cfg *p) __asm__("FUN_0809d0a0");

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline int nv_port_differs(nv_cap *self, nv_vport *s)
{
    nv_vstd *cur = self->std;
    if (s->force)
        return 1;
    if (s->en && s->std != cur->x4)
        return 1;
    return 0;
}

int nv_set_display_mode(nv_cap *self)
{
    nv_disp *d = nv_display_get(self);
    nv_mode md;
    md.a = -1;
    md.b = 0;
    md.c = 0;
    md.d = -1;
    md.e = 0;
    if (d) {
        nv_vstd *v = self->std;
        md.a = v->x4;
        md.d = v->x0;
        md.b = v->x48;
        md.c = v->x52;
        d->vt->set_mode(d, &md);
    }
    return 0;
}

int nv_set_video_cfg(nv_cap *self, nv_vcfg *p)
{
    int changed = 0;
    void *c;
    int idx = p->idx;
    if (p->port.force || nv_port_differs(self, &p->port))
        changed = 1;
    c = self->cfgs + idx * 80;
    nv_cfg_set(c);
    if (p->port.force)
        self->std = (nv_vstd *)c;
    if (changed)
        nv_vip_reconfigure(self);
    nedl_reset_a(self->reset, 1);
    return 0;
}

int nv_capture_start(nv_cap *self, nedl_msg *m)
{
    int zero = 0;
    self->running = 1;
    nv_stop_all(self);
    self->u.st.start = 0;
    self->u.st.elapsed = 0;
    self->u.st.frames = 0;
    self->u.st.dropped = 0;
    self->u.st.vip_frames = 0;
    self->u.st.x28 = 0;
    self->u.st.x30 = 0;
    __asm__ ("" : "+r" (zero));
    self->u.st.pending = zero;
    self->x538 = zero;
    if (__builtin_expect(self->sink != 0, 0)) {
        self->sink->vt->release(self->sink);
        self->released = 1;
    }
    nedl_free_bufs(self);
    nedl_notifier *n = &self->u.n.ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 6);
    if (self->vip && nv_vip_start(self->vip, self->vip_arg, self->bufs) < 0)
        nv_trace_print(nv_trace_get(), 1, s_start_failed);
    if (self->clear) {
        nv_surf_fill(self->fill_surf, 0, nv_surf_pitch(self, self->surf), self->color, self->lines * nv_surf_lines(self, self->surf));
        self->clear = 0;
        self->dirty = 1;
        self->x510 = 0;
    }
    return 0;
}

int nv_capture_stop(nv_cap *self, nedl_msg *m)
{
    register char *b __asm__("r2") = (char *)self + 0x4fc;
    __asm__ ("" : "+r" (b));
    *(int *)(b + 44) = 0;
    nedl_notifier *n = &self->u.n.ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 7);
    if (self->vip && nv_vip_stop(self->vip) < 0)
        nv_trace_print(nv_trace_get(), 1, s_stop_failed);
    nv_stop_all(self);
    nedl_reset_b(self);
    if (__builtin_expect(self->sink != 0, 0)) {
        self->sink->vt->release(self->sink);
        self->released = 1;
    }
    nedl_free_bufs(self);
    return 0;
}


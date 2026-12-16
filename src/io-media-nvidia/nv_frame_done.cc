/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_point {
    short x;
    short y;
};

struct nv_rect {
    nv_point p0;
    nv_point p1;
    void set(int x0, int y0, int x1, int y1)
    {
        p0.x = x0;
        p0.y = y0;
        p1.x = x1;
        p1.y = y1;
    }
};

struct nv_rect_state {
    int mode;
    nv_rect a;
    nv_rect b;
    unsigned int count;
    int active;
};

struct urect {
    int x;
    int y;
    unsigned w;
    unsigned h;
};

struct fit_mode {
    int on;
    int x4;
};

struct nv_sobj;
struct nv_sobj_vt {
    int (*frame)(nv_sobj *o, int idx);
    int (*release)(nv_sobj *o);
    int (*done)(nv_sobj *o);
    void *pad3;
    int (*notify)(nv_sobj *o, int id, int what);
};
struct nv_sobj {
    nv_sobj_vt *vt;
};

struct nvma_surf {
    char pad[20];
    int mode;
};

struct nvma_layer;
struct nvma_mixer {
    char pad[81];
    char dirty;
};

struct nv_vstd {
    int x0;
    int x4;
    int x8;
    nv_rect_state pad;
};

struct nv_vstd2 {
    int x0;
    int x4;
    int x8;
    int a[4];
    int pad1c;
    int b[4];
};

struct nv_slot {
    nvma_surf *surf;
    int pending;
};

struct nv_cap {
    char pad0[0x214];
    int lines;
    int x218;
    char pad21c[0x224 - 0x21c];
    int x224;
    int dirty;
    char pad22c[0x240 - 0x22c];
    unsigned idx;
    char pad244[0x28c - 0x244];
    nvma_surf *surfs[4];
    nvma_layer *layer;
    nvma_mixer *mixer;
    char pad2a4[0x2bc - 0x2a4];
    nvma_surf *fill_surf;
    nv_slot slots[4];
    unsigned w;
    unsigned h;
    urect rect_a;
    urect rect_b;
    float aspect;
    int x30c;
    char pad310[0x340 - 0x310];
    char iq[0x370 - 0x340];
    int shown;
    nv_sobj *sink;
    char pad378[0x384 - 0x378];
    nv_rect src;
    nv_rect dst;
    nv_rect_state bars;
    char pad3b0[0x3ec - 0x3b0];
    nv_sobj *prof;
    int prof_id;
    char pad3f4[0x494 - 0x3f4];
    nv_vstd2 *std;
    unsigned out_w;
    unsigned out_h;
    float out_aspect;
    char pad4a4[0x4ac - 0x4a4];
    fit_mode fit;
    char pad4b4[0x528 - 0x4b4];
    int running;
    int pad52c;
    int clear;
    int released;
    unsigned frames;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
extern const char s_render_failed[] __asm__("s_082a58b4");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int nv_get_error(void) __asm__("FUN_08150aa0");
const char *nv_error_str(int err) __asm__("FUN_081506a0");
int nvma_layer_show(nvma_surf *s, nvma_layer *l) __asm__("FUN_0814d2c0");
int nvma_layer_surf_done(nvma_surf *s, nvma_layer *l, unsigned long long *out) __asm__("FUN_0814cfc0");
int nvma_layer_surf_poll(nvma_surf *s, nvma_layer *l, int *busy, unsigned long long *out) __asm__("FUN_0814d0a0");
int nvma_mixer_render(nvma_mixer *m, nvma_surf *src, const nv_rect *srect, nvma_surf *dst, const nv_rect *drect,
                      nvma_surf *sub, const nv_rect *subrect) __asm__("FUN_08148a40");
int nv_iqueue_put(void *q, void *const *v, int timeout) __asm__("FUN_080a2160");
void nv_rect_state_set_mode(nv_rect_state *s, int mode) __asm__("FUN_080a0b20");
int nv_rect_state_mode(const nv_rect_state *s) __asm__("FUN_080a0b40");
void nv_rect_state_set_a(nv_rect_state *s, int x, int y, int w, int h) __asm__("FUN_080a0ba0");
void nv_rect_state_set_b(nv_rect_state *s, int x, int y, int w, int h) __asm__("FUN_080a0be0");
const nv_rect *nv_rect_state_a(nv_rect_state *s) __asm__("FUN_080a0c20");
const nv_rect *nv_rect_state_b(nv_rect_state *s) __asm__("FUN_080a0c40");
int nv_rect_state_pending(nv_rect_state *s) __asm__("FUN_080a0c80");
int nedl_aspect_fit(nv_cap *self, nvma_surf *s, nv_rect *src, nv_rect *dst, float out_aspect, float aspect, urect a,
                    urect b, int m0, int m1) __asm__("FUN_0809e420");
void nedl_render_black_bar(nv_cap *self, nvma_surf *s, const nv_rect *r) __asm__("FUN_0809e8e0");

extern "C" int aa_weave(void *cap);
extern "C" void aa_capstat(void *cap);
extern "C" int aa_single(int first);
extern "C" int aa_early_skip(void *sink, void *surf);
extern "C" void aa_wait_begin(void *sink);
extern "C" void aa_wait_end(void);
int nv_frame_done(nv_cap *self, nvma_surf *v, bool f) __asm__("FUN_0809d4c0");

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

static inline nv_rect nv_rect_make(int x0, int y0, int x1, int y1)
{
    nv_rect r;
    r.p0.x = x0;
    r.p0.y = y0;
    r.p1.x = x1;
    r.p1.y = y1;
    return r;
}

int nv_frame_done(nv_cap *self, nvma_surf *v, bool f)
{
    if (!self->running)
        return 0;
    int weave = aa_weave(self);
    int one = aa_single(f);
    if (one && !f)
        return 0;
    if (one && self->shown && self->sink && aa_early_skip(self->sink, v)) {
        nv_iqueue_put(self->iq, (void *const *)&v, -1);
        return 0;
    }
    aa_capstat(self);
    nvma_surf *s = self->surfs[self->idx];
    int m = 1;
    if (!f)
        m = 2;
    v->mode = weave ? 0 : m;
    self->mixer->dirty = 1;
    nvma_surf *fill = 0;
    nv_rect sub;
    {
        nv_rect t;
        short *q0 = &t.p0.x;
        q0[0] = 0;
        q0[1] = 0;
        short *q1 = &t.p1.x;
        q1[0] = self->lines;
        q1[1] = self->x218;
        memcpy(&sub, &t, 8);
    }
    if (__builtin_expect(self->dirty && self->x224 && self->std->x0 == 1, 1))
        fill = self->fill_surf;
    if (self->shown) {
        if (self->sink) {
            if (self->prof && self->prof_id != -1)
                self->prof->vt->notify(self->prof, self->prof_id, 8);
            if (f)
                aa_wait_begin(self->sink);
            self->sink->vt->frame(self->sink, self->idx);
            if (f)
                aa_wait_end();
        }
    } else {
        int busy = 0;
        nvma_layer_surf_poll(s, self->layer, &busy, 0);
        if (busy == 1)
            nvma_layer_surf_done(s, self->layer, 0);
    }
    if (self->prof && self->prof_id != -1)
        self->prof->vt->notify(self->prof, self->prof_id, 3);
    if (one) {
        nv_slot *o = &self->slots[(self->idx + 2) & 3];
        if (o->surf && o->pending) {
            nv_iqueue_put(self->iq, (void *const *)o, -1);
            o->pending = 0;
        }
    }
    if (self->slots[self->idx].surf && self->slots[self->idx].pending)
        nv_iqueue_put(self->iq, (void *const *)&self->slots[self->idx], -1);
    if (nv_rect_state_mode(&self->bars)) {
        nv_vstd2 *std = self->std;
        if (!std->x0 || (!std->x8 && self->x30c)) {
            self->dst.set(std->a[0], std->a[1], std->a[2], std->a[3]);
            self->src.set(std->b[0], std->b[1], std->b[2], std->b[3]);
            nv_rect_state_set_a(&self->bars, 0, 0, self->w, self->h >> 1);
            nv_rect_state_set_b(&self->bars, 0, self->h >> 1, self->w, self->h);
        } else if (self->out_aspect < 0.1) {
            self->dst.set(0, 0, self->out_w, self->out_h);
            self->src.set(0, 0, self->w, self->h);
            nv_rect_state_set_a(&self->bars, 0, 0, self->w, self->h >> 1);
            nv_rect_state_set_b(&self->bars, 0, self->h >> 1, self->w, self->h);
        } else
            nedl_aspect_fit(self, s, &self->src, &self->dst, self->out_aspect, self->aspect, self->rect_a,
                            self->rect_b, self->fit.on, self->fit.x4);
        nv_rect_state_set_mode(&self->bars, 0);
    }
    if (nv_rect_state_pending(&self->bars)) {
        nv_rect a;
        nv_rect b;
        memcpy(&a, nv_rect_state_a(&self->bars), 8);
        memcpy(&b, nv_rect_state_b(&self->bars), 8);
        nedl_render_black_bar(self, s, &a);
        nedl_render_black_bar(self, s, &b);
    }
    self->slots[self->idx].surf = v;
    self->slots[self->idx].pending = one || !f;
    if (!nvma_mixer_render(self->mixer, s, &self->src, v, &self->dst, fill, &sub))
        nv_trace_print(nv_trace_get(), 1, s_render_failed, nv_error_str(nv_get_error()));
    if (!self->shown)
        nvma_layer_show(s, self->layer);
    if (++self->idx > 3)
        self->idx -= 4;
    if (++self->frames > 30 && self->sink && self->released) {
        self->sink->vt->done(self->sink);
        self->released = 0;
    }
    return 0;
}

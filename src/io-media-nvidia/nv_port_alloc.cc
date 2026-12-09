/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_vstd {
    int x0;
    int x4;
    int pad[10];
    unsigned short x48;
    unsigned short x50;
    unsigned short x52;
};

struct nv_cap;

struct nv_grab {
    nv_grab(nv_cap *cap, void *clock, void *sem, void *q);
    char m[0x128];
};

__asm__(".set _ZN7nv_grabC1EP6nv_capPvS2_S2_, FUN_0809ed20");

struct nv_cap {
    char pad0[0x20c];
    void *clock;
    nv_grab *grab;
    char pad214[0x288 - 0x214];
    void *nvma;
    char pad28c[0x2a4 - 0x28c];
    void *bufs[5];
    void *vip;
    char pad2bc[0x310 - 0x2bc];
    char sem[0x340 - 0x310];
    char queue[0x494 - 0x340];
    nv_vstd *std;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
extern const float nv_rate_pal __asm__("d_082a5aa0");
extern const float nv_rate_ntsc __asm__("d_082a5a9c");
extern const char s_create_failed[] __asm__("s_082a57c0");
extern const char s_surface_failed[] __asm__("s_082a5788");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int nv_get_error(void) __asm__("FUN_08150aa0");
const char *nv_error_str(int err) __asm__("FUN_081506a0");
void *nvma_vip_create(void *dev, unsigned int sel, unsigned int fourcc, unsigned int mask) __asm__("FUN_081561a0");
void *nvma_yuv_surf_create(void *dev, int fourcc, unsigned short w, unsigned short h) __asm__("FUN_08147c20");
struct nvma_rect;
int nvma_surf_fill(void *p, const nvma_rect *r, unsigned color) __asm__("FUN_081482e0");
int nv_stop_all(nv_cap *self) __asm__("FUN_0809d420");
int nv_grab_set_rate(nv_grab *g, float f) __asm__("FUN_0809f9c0");

int nv_port_alloc(nv_cap *self) __asm__("FUN_0809b4a0");
static inline bool nv_pal(nv_vstd *s) { return s->x4 == 1; }

static inline nv_trace *nv_trace_get()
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

static inline unsigned nv_ayuv(unsigned a, unsigned y, unsigned u, unsigned v)
{
    return a << 24 | y << 16 | u << 8 | v;
}

int nv_port_alloc(nv_cap *self)
{
    unsigned int i;
    self->vip = nvma_vip_create(self->nvma, nv_pal(self->std) ? 2 : 1, 0x3231564e, 0);
    if (__builtin_expect(!self->vip, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_create_failed, nv_error_str(nv_get_error()));
        return 0x8000000a;
    }
    for (i = 0; i < 5; i++) {
        self->bufs[i] = nvma_yuv_surf_create(self->nvma, 0x3231564e, self->std->x48, self->std->x52);
        if (__builtin_expect(!self->bufs[i], 0)) {
            nv_trace_print(nv_trace_get(), 1, s_surface_failed, i, nv_error_str(nv_get_error()));
            return 0x8000000a;
        }
        nvma_surf_fill(self->bufs[i], 0, nv_ayuv(0xff, 0x10, 0x80, 0x80));
    }
    nv_stop_all(self);
    self->grab = new nv_grab(self, self->clock, self->sem, self->queue);
    float f = self->std->x4 == 1 ? nv_rate_pal : nv_rate_ntsc;
    nv_grab_set_rate(self->grab, f);
    return 0;
}

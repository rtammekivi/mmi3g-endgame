/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_surface {
    char pad0[20];
    unsigned char b20;
    unsigned char b21;
    unsigned char b22;
    unsigned char b23;
    unsigned char b24;
    unsigned char b25;
    char pad26[2];
    int key;
};

struct nv_device {
    char pad0[12];
    int flags;
};

struct nvma_state {
    int pad0[3];
    struct nv_device *dev;
    struct nv_surface *surf[4];
    void *output;
    void *mixer;
};

struct nv_subpic_cfg {
    char pad0[24];
    unsigned short width;
    char pad26[2];
    unsigned short height;
    char pad30[6];
    int enabled;
};

struct nv_out_cfg {
    void *subpic;
    char pad4[32];
    unsigned short width;
    char pad38[2];
    unsigned short height;
};

struct nv_video_cfg {
    char pad0[48];
    unsigned short width;
    char pad50[2];
    unsigned short height;
};

struct nedl {
    char pad0[0x1fc];
    struct nv_subpic_cfg subpic;
    char pad224[0x230 - 0x224];
    float aspect;
    char pad234[0x23c - 0x234];
    int format;
    char pad240[0x248 - 0x240];
    char palette[0x27c - 0x248];
    struct nvma_state nvma;
    char pad2a4[0x2bc - 0x2a4];
    struct nv_out_cfg out;
    char pad2e8[0x370 - 0x2e8];
    int no_output;
    char pad374[0x494 - 0x374];
    struct nv_video_cfg *video;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
#define NV_TRACE (&nv_trace_obj)
extern char nv_trace_guard __asm__("d_0838079c");
#define NV_TRACE_GUARD (&nv_trace_guard)

int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

int nv_get_error(void) __asm__("FUN_08150aa0");
const char *nv_error_str(int err) __asm__("FUN_081506a0");
int nvma_object_destroy(void *o) __asm__("FUN_08151fa0");
struct nv_surface *nvma_surface_create(struct nv_device *dev, unsigned int w, unsigned int h) __asm__("FUN_0814c000");
int nvma_surface_clear(struct nv_surface *s, int a, int b, int c, int d, int e) __asm__("FUN_0814a980");
void *nvma_mixer_create(struct nv_device *dev, int fourcc, unsigned int w, unsigned int h, int flags) __asm__("FUN_08148640");
void *nvma_subpic_create(struct nv_device *dev, unsigned int w, unsigned int h) __asm__("FUN_08149c60");
int nvma_subpic_set_palette(void *s, void *palette) __asm__("FUN_08149d40");

extern const char s_clear_surface_failed[] __asm__("s_082a56a0");
extern const char s_create_surface_failed[] __asm__("s_082a56c0");
extern const char s_create_mixer_failed[] __asm__("s_082a56f4");
extern const char s_set_palette_failed[] __asm__("s_082a571c");
extern const char s_create_subpic_failed[] __asm__("s_082a5750");

static __inline__ struct nv_trace *nv_trace_get(void)
{
    if (*NV_TRACE_GUARD == 0) {
        struct nv_trace *t = NV_TRACE;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = _Znaj(0x2000);
        *NV_TRACE_GUARD = 1;
        atexit(nv_trace_tcf);
    }
    return NV_TRACE;
}

int nedl_output_destroy(struct nedl *self) __asm__("FUN_0809af20");
int nedl_surfaces_create(struct nedl *self) __asm__("FUN_0809af60");
int nedl_surfaces_destroy(struct nedl *self) __asm__("FUN_0809b140");
int nedl_mixer_create(struct nedl *self) __asm__("FUN_0809b1a0");
extern int aa_vip_width;
int aa_vip_w(int w, int h);
int nedl_mixer_destroy(struct nedl *self) __asm__("FUN_0809b2a0");
int nedl_subpic_create(struct nedl *self) __asm__("FUN_0809b2e0");
int nedl_subpic_destroy(struct nedl *self) __asm__("FUN_0809b460");

int nedl_output_destroy(struct nedl *self)
{
    struct nvma_state *s = &self->nvma;
    if (s->output) {
        nvma_object_destroy(s->output);
        s->output = 0;
    }
    return 0;
}

int nedl_surfaces_create(struct nedl *self)
{
    struct nv_out_cfg *o;
    unsigned int i;
    for (i = 0; i < 4; i++) {
        o = &self->out;
        self->nvma.surf[i] = nvma_surface_create(self->nvma.dev, o->width, o->height);
        if (__builtin_expect(self->nvma.surf[i] == 0, 0)) {
            nv_trace_print(nv_trace_get(), 1, s_create_surface_failed, i, nv_error_str(nv_get_error()));
            return 0x8000000a;
        }
        self->nvma.surf[i]->b20 = 0;
        self->nvma.surf[i]->b20 = 0;
        self->nvma.surf[i]->b21 = 13;
        self->nvma.surf[i]->b22 = 14;
        self->nvma.surf[i]->b23 = 13;
        self->nvma.surf[i]->b24 = 14;
        self->nvma.surf[i]->b25 = 2;
        self->nvma.surf[i]->key = -1;
        if (nvma_surface_clear(self->nvma.surf[i], 0, 0, 0, 0, 0) == 0)
            nv_trace_print(nv_trace_get(), 1, s_clear_surface_failed);
    }
    return 0;
}

int nedl_surfaces_destroy(struct nedl *self)
{
    struct nv_surface **surf = self->nvma.surf;
    unsigned int i;
    for (i = 0; i < 4; i++, surf++) {
        if (*surf) {
            nvma_object_destroy(*surf);
            *surf = 0;
        }
    }
    return 0;
}

int nedl_mixer_create(struct nedl *self)
{
    struct nvma_state *s = &self->nvma;
    int f = s->dev->flags & 127;
    aa_vip_width = aa_vip_w(self->video->width, self->video->height);
    s->mixer = nvma_mixer_create(s->dev, 0x3231564e, self->video->width, self->video->height, f);
    if (__builtin_expect(s->mixer == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_create_mixer_failed, nv_error_str(nv_get_error()));
        return 0x8000000a;
    }
    return 0;
}

int nedl_mixer_destroy(struct nedl *self)
{
    struct nvma_state *s = &self->nvma;
    if (s->mixer) {
        nvma_object_destroy(s->mixer);
        s->mixer = 0;
    }
    return 0;
}

int nedl_subpic_create(struct nedl *self)
{
    struct nv_subpic_cfg *c = &self->subpic;
    if (c->enabled) {
        self->out.subpic = nvma_subpic_create(self->nvma.dev, c->width, c->height);
        if (__builtin_expect(self->out.subpic == 0, 0)) {
            nv_trace_print(nv_trace_get(), 1, s_create_subpic_failed, nv_error_str(nv_get_error()));
            return 0x8000000a;
        }
        if (__builtin_expect(nvma_subpic_set_palette(self->out.subpic, self->palette) == 0, 0)) {
            nv_trace_print(nv_trace_get(), 1, s_set_palette_failed, nv_error_str(nv_get_error()));
            return 0x8000000a;
        }
    }
    return 0;
}

int nedl_subpic_destroy(struct nedl *self)
{
    if (self->out.subpic) {
        nvma_object_destroy(self->out.subpic);
        self->out.subpic = 0;
    }
    return 0;
}

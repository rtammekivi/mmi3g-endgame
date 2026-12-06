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
struct nv_device *nvma_create(void) __asm__("FUN_081519c0");
int nvma_version(int *major, int *minor) __asm__("FUN_08150ac0");
int nvma_rm_version(int *v) __asm__("FUN_08150ae0");

extern const char s_rm_version_failed[] __asm__("s_082a55ec");
extern const char s_version_failed[] __asm__("s_082a5618");
extern const char s_create_nvma_failed[] __asm__("s_082a5634");
extern const char s_nvma_exists[] __asm__("s_082a565c");

static __inline__ struct nv_trace *nv_trace_get(void)
{
    if (*NV_TRACE_GUARD == 0) {
        struct nv_trace *t = NV_TRACE;
        t->x0 = 1;
        t->x4 = 0;
        t->size = 0x2000;
        t->level = 3;
        t->buf = _Znaj(0x2000);
        *NV_TRACE_GUARD = 1;
        atexit(nv_trace_tcf);
    }
    return NV_TRACE;
}

int nedl_nvma_init(struct nedl *self) __asm__("FUN_0809abc0");

int nedl_nvma_init(struct nedl *self)
{
    struct nvma_state *s = &self->nvma;
    int major, minor, rm, ok;
    if (__builtin_expect(s->dev != 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_nvma_exists);
        return 0x8000000a;
    }
    s->dev = nvma_create();
    if (__builtin_expect(s->dev == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_create_nvma_failed, nv_error_str(nv_get_error()));
        return 0x8000000a;
    }
    ok = nvma_version(&major, &minor);
    if (__builtin_expect(ok == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_version_failed);
        return 0x8000000a;
    }
    ok = nvma_rm_version(&rm);
    if (__builtin_expect(ok == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_rm_version_failed);
        return 0x8000000a;
    }
    return 0;
}

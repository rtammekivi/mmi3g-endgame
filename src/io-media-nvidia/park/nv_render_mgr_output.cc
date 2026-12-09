/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __fpscr_values=0x0837a6b4 */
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

void ipc_trace_tcf(void) __asm__("FUN_08112540");
void nv_trace_printf(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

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
        atexit(ipc_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_width[] __asm__("s_082b1498");
extern const char s_height[] __asm__("s_082b14ac");
extern const char s_aspect[] __asm__("s_082b14c0");
extern const char s_refresh[] __asm__("s_082b14dc");
extern const char s_crt[] __asm__("s_082b14f8");
extern const char s_direct[] __asm__("s_082b1514");
extern const char s_edid[] __asm__("s_082b1530");
extern const char s_path[] __asm__("s_082b1540");
extern const char s_any[] __asm__("s_082b1544");
extern const char s_tmds[] __asm__("s_082b1560");
extern const char s_lvds[] __asm__("s_082b157c");

struct NvSize {
    int w;
    int h;
};

struct NvRect {
    int x;
    int y;
    NvSize size;
};

struct NvOutCfg {
    int width;
    int height;
    float aspect;
    float refresh;
    int monitor;
    int direct;
    int edid_size;
    void *edid;
};

struct NvOutMode {
    int x0;
    int width;
    int height;
    int refresh;
    int x16;
    float aspect;
    int x24;
    int monitor;
    int x32;
    int x36;
    int x40;
    int x44;
    void *edid;
    int edid_size;
};

struct NvOutInfo {
    int x0[5];
    int id;
};

struct NvRenderCb {
    void *vt;
};

struct NvRenderIf;
struct NvRenderIfVt {
    int (*create)(NvRenderIf *o, const char *path, NvRenderCb *cb, bool windowed, NvSize size, NvOutInfo *out);
    int (*release)(NvRenderIf *o);
    void *s2[4];
    int (*set_mode)(NvRenderIf *o, int *x8, NvOutMode *m);
};
struct NvRenderIf {
    NvRenderIfVt *vt;
};

NvRenderIf *nv_iface_get1(void) __asm__("FUN_08096720");

struct CNvmRenderManagerBase {
    void *vt;
};

struct CNvmRenderManager : CNvmRenderManagerBase, NvRenderCb {
    int x8;
    int id;
    NvRect rect;
    int SetOutput(NvOutCfg *c) __asm__("FUN_0810e620");
};

int CNvmRenderManager::SetOutput(NvOutCfg *c)
{
    if (!c->width || !c->height)
        return 0x8000000f;
    if (c->aspect == 0.0f || c->refresh == 0.0f)
        return 0x8000000f;
    nv_trace_printf(nv_trace_get(), 3, s_width, c->width);
    nv_trace_printf(nv_trace_get(), 3, s_height, c->height);
    nv_trace_printf(nv_trace_get(), 3, s_aspect, (double)c->aspect);
    nv_trace_printf(nv_trace_get(), 3, s_refresh, (double)c->refresh);
    switch (c->monitor) {
    case 0:
        nv_trace_printf(nv_trace_get(), 3, s_crt);
        break;
    case 1:
        nv_trace_printf(nv_trace_get(), 3, s_lvds);
        break;
    case 2:
        nv_trace_printf(nv_trace_get(), 3, s_tmds);
        break;
    case 3:
        nv_trace_printf(nv_trace_get(), 3, s_any);
        break;
    }
    nv_trace_printf(nv_trace_get(), 3, s_direct, c->direct);
    nv_trace_printf(nv_trace_get(), 3, s_edid, c->edid_size);
    NvRenderIf *o = nv_iface_get1();
    NvRect r = {0, 0, {c->width, c->height}};
    rect = r;
    NvOutInfo info;
    if (__builtin_expect(o->vt->create(o, s_path, c->direct ? (NvRenderCb *)this : 0, c->direct == 0, rect.size, &info) < 0, 1))
        return 0x8000000a;
    id = info.id;
    NvOutMode m = {1, c->width, c->height};
    m.refresh = (int)c->refresh;
    m.x16 = 3;
    m.aspect = c->aspect;
    m.x24 = 1;
    switch (c->monitor) {
    case 0:
        m.monitor = 1;
        break;
    case 1:
        m.monitor = 2;
        break;
    case 2:
        m.monitor = 3;
        break;
    case 3:
        m.monitor = 0;
        break;
    }
    m.edid_size = c->edid_size;
    m.edid = c->edid;
    if (o->vt->set_mode(o, &x8, &m) < 0) {
        o->vt->release(o);
        return 0x8000000a;
    }
    return 0;
}

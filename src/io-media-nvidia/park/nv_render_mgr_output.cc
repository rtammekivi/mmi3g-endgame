/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
    if (nv_trace_guard == 0) {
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
    unsigned long w;
    unsigned long h;
};

struct NvPoint {
    int x;
    int y;
};

struct NvRect {
    NvPoint pos;
    NvSize size;
};

enum NvMonitor { MON0 = 0, MON1 = 1, MON2 = 2, MON3 = 3 };
enum NvMode0 { M0_1 = 1 };
enum NvMode16 { M16_3 = 3 };
enum NvMode24 { M24_1 = 1 };

struct NvOutCfg {
    int width;
    int height;
    float aspect;
    float refresh;
    NvMonitor monitor;
    int direct;
    int edid_size;
    void *edid;
};

struct NvOutMode {
    NvMode0 x0;
    int width;
    int height;
    int refresh;
    NvMode16 x16;
    float aspect;
    NvMode24 x24;
    NvMonitor monitor;
    int x32;
    int x36;
    int x40;
    int x44;
    void *edid;
    int edid_size;
};

struct NvOutInfo {
    int x0[5];
    long id;
};

struct NvRenderCb {
    void *vt;
};

struct NvRenderIf {
    virtual int create(const char *path, NvRenderCb *cb, bool windowed, unsigned long w, unsigned long h, NvOutInfo *out) = 0;
    virtual int release() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual int set_mode(int *x8, NvOutMode *m) = 0;
};

NvRenderIf *nv_iface_get1(void) __asm__("FUN_08096720");

struct CNvmRenderManagerBase {
    void *vt;
};

struct CNvmRenderManager : CNvmRenderManagerBase, NvRenderCb {
    int x8;
    long id;
    NvRect rect;
    int SetOutput(NvOutCfg *c) __asm__("FUN_0810e620");
};

int CNvmRenderManager::SetOutput(NvOutCfg *c)
{
    if (__builtin_expect(!c->width, 0))
        return 0x8000000f;
    if (__builtin_expect(!c->height, 0))
        return 0x8000000f;
    if (__builtin_expect(c->aspect == 0.0f, 0))
        return 0x8000000f;
    if (__builtin_expect(c->refresh == 0.0f, 0))
        return 0x8000000f;
    nv_trace_printf(nv_trace_get(), 3, s_width, c->width);
    nv_trace_printf(nv_trace_get(), 3, s_height, c->height);
    nv_trace_printf(nv_trace_get(), 3, s_aspect, (double)c->aspect);
    nv_trace_printf(nv_trace_get(), 3, s_refresh, (double)c->refresh);
    if (c->monitor == 0)
        nv_trace_printf(nv_trace_get(), 3, s_crt);
    else if (c->monitor == 1)
        nv_trace_printf(nv_trace_get(), 3, s_lvds);
    else if (c->monitor == 2)
        nv_trace_printf(nv_trace_get(), 3, s_tmds);
    else if (c->monitor == 3)
        nv_trace_printf(nv_trace_get(), 3, s_any);
    nv_trace_printf(nv_trace_get(), 3, s_direct, c->direct);
    nv_trace_printf(nv_trace_get(), 3, s_edid, c->edid_size);
    NvRenderIf *o = nv_iface_get1();
    NvOutInfo info;
    NvRect *rp = &this->rect;
    NvRect r;
    unsigned long w = c->width, h = c->height;
    r.pos.x = 0;
    r.pos.y = 0;
    rp->pos = r.pos;
    r.size.w = w;
    r.size.h = h;
    rp->size = r.size;
    int cr = o->create(s_path, c->direct ? this : 0, c->direct == 0, rp->size.w, rp->size.h, &info);
    if ((unsigned)cr >> 31)
        return 0x8000000a;
    this->id = info.id;
    NvOutMode m = {M0_1, c->width, c->height};
    m.refresh = (int)c->refresh;
    m.x24 = M24_1;
    m.x16 = M16_3;
    m.aspect = c->aspect;
    if (c->monitor == 1)
        m.monitor = MON2;
    else if (c->monitor == 2)
        m.monitor = MON3;
    else if (c->monitor == 0)
        m.monitor = MON1;
    else if (c->monitor == 3)
        m.monitor = MON0;
    m.edid_size = c->edid_size;
    m.edid = c->edid;
    if (o->set_mode(&this->x8, &m) < 0) {
        o->release();
        return 0x8000000a;
    }
    return 0;
}

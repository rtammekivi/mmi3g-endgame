/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZdlPv=0x08045420 */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdlPv(void *p);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void vbase_trace_tcf(void) __asm__("FUN_080dece0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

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
        atexit(vbase_trace_tcf);
    }
    return &nv_trace_obj;
}

extern char vt_d71c __asm__("d_082ad71c");

struct NvObj;
struct NvObjVt {
    void *v0;
    int (*release)(NvObj *o);
    int (*f2)(NvObj *o);
    void (*f3)(NvObj *o, int ev);
    int (*f4)(NvObj *o);
    int (*f5)(NvObj *o);
    long long (*now)(NvObj *o);
    int (*f7)(NvObj *o);
    int (*f8)(NvObj *o, void *a);
    int (*f9)(NvObj *o);
    int (*f10)(NvObj *o, void *a);
};
struct NvObj {
    NvObjVt *vt;
};

struct NvVbPriv {
    char pad[40];
    NvObj *ev;
    char pad44[8];
    unsigned int late;
    long long last;
};

struct NvVb {
    char pad[0x93c];
    NvVbPriv priv;
};

int nvvb_f2(NvVb *m) __asm__("FUN_080de080");
int nvvb_f2(NvVb *m)
{
    return m->priv.ev->vt->f2(m->priv.ev);
}

int nvvb_f3(NvVb *m) __asm__("FUN_080de0a0");
int nvvb_f3(NvVb *m)
{
    NvObj *o = m->priv.ev;
    return ((int (*)(NvObj *))o->vt->f3)(o);
}

int nvvb_f4(NvVb *m) __asm__("FUN_080de0c0");
int nvvb_f4(NvVb *m)
{
    return m->priv.ev->vt->f4(m->priv.ev);
}

NvObj *nvvb_clock(char *p) __asm__("FUN_080e1ba0");

void nvvb_late(NvVb *m, int mode, long long t) __asm__("FUN_080de0e0");
void nvvb_late(NvVb *m, int mode, long long t)
{
    if (mode == 1) {
        NvObj *c = nvvb_clock((char *)m + 8);
        long long d = c->vt->now(c) - t;
        NvVbPriv *p = &m->priv;
        if (d >= p->last) {
            p->late++;
            if (p->late > 10) {
                p->ev->vt->f3(p->ev, 0x8000001f);
                p->late = 0;
            }
        } else if (p->late) {
            p->late--;
        }
        m->priv.last = d;
    } else {
        NvVbPriv *p = &m->priv;
        if (p->late) {
            p->late--;
            p->last = 0;
        }
    }
}

int nvvb_clock_f(char *p) __asm__("FUN_080e12e0");

int nvvb_f1c0(char *p) __asm__("FUN_080de1c0");
int nvvb_f1c0(char *p)
{
    return nvvb_clock_f(p + 8);
}

int nv_dd300(char *p) __asm__("FUN_080dd300");
int nv_dd4c0(char *p) __asm__("FUN_080dd4c0");
int nv_dd680(char *p) __asm__("FUN_080dd680");
int nv_dd6e0(char *p) __asm__("FUN_080dd6e0");
int nv_dd720(char *p) __asm__("FUN_080dd720");
int nv_dd800(char *p) __asm__("FUN_080dd800");
int nv_dd880(char *p) __asm__("FUN_080dd880");
int nv_dd8c0(char *p) __asm__("FUN_080dd8c0");
int nv_dd8e0(char *p) __asm__("FUN_080dd8e0");
int nv_ddbc0(char *p) __asm__("FUN_080ddbc0");
int nv_ddbe0(char *p) __asm__("FUN_080ddbe0");

int t_080de1e0(char *p) __asm__("FUN_080de1e0");
int t_080de1e0(char *p)
{
    return nv_dd300(p + ((int *)(*(char **)p - 64))[11]);
}

int t_080de200(char *p) __asm__("FUN_080de200");
int t_080de200(char *p)
{
    return nv_dd300(p - 200);
}

int t_080de220(char *p) __asm__("FUN_080de220");
int t_080de220(char *p)
{
    return nv_dd300(p - 76);
}

int t_080de240(char *p) __asm__("FUN_080de240");
int t_080de240(char *p)
{
    return nv_dd300(p - 72);
}

int t_080de260(char *p) __asm__("FUN_080de260");
int t_080de260(char *p)
{
    return nv_dd300(p - 8);
}

int t_080de280(char *p) __asm__("FUN_080de280");
int t_080de280(char *p)
{
    return nv_dd4c0(p + ((int *)(*(char **)p - 64))[11]);
}

int t_080de2a0(char *p) __asm__("FUN_080de2a0");
int t_080de2a0(char *p)
{
    return nv_dd4c0(p - 200);
}

int t_080de2c0(char *p) __asm__("FUN_080de2c0");
int t_080de2c0(char *p)
{
    return nv_dd4c0(p - 76);
}

int t_080de2e0(char *p) __asm__("FUN_080de2e0");
int t_080de2e0(char *p)
{
    return nv_dd4c0(p - 72);
}

int t_080de300(char *p) __asm__("FUN_080de300");
int t_080de300(char *p)
{
    return nv_dd4c0(p - 8);
}

int t_080de320(char *p) __asm__("FUN_080de320");
int t_080de320(char *p)
{
    return nv_dd680(p - 8);
}

int t_080de340(char *p) __asm__("FUN_080de340");
int t_080de340(char *p)
{
    return nv_dd6e0(p - 8);
}

int t_080de360(char *p) __asm__("FUN_080de360");
int t_080de360(char *p)
{
    return nv_dd720(p - 8);
}

int t_080de380(char *p) __asm__("FUN_080de380");
int t_080de380(char *p)
{
    return nv_dd800(p - 8);
}

int t_080de3a0(char *p) __asm__("FUN_080de3a0");
int t_080de3a0(char *p)
{
    return nv_dd880(p - 8);
}

int t_080de3c0(char *p) __asm__("FUN_080de3c0");
int t_080de3c0(char *p)
{
    return nv_dd8c0(p - 8);
}

int t_080de3e0(char *p) __asm__("FUN_080de3e0");
int t_080de3e0(char *p)
{
    return nv_dd8e0(p - 8);
}

int t_080de400(char *p) __asm__("FUN_080de400");
int t_080de400(char *p)
{
    return nv_ddbc0(p - 200);
}

int t_080de420(char *p) __asm__("FUN_080de420");
int t_080de420(char *p)
{
    return nv_ddbe0(p - 200);
}

int t_080de440(char *p) __asm__("FUN_080de440");
int t_080de440(char *p)
{
    return nvvb_f2((NvVb *)(p - 8));
}

int t_080de460(char *p) __asm__("FUN_080de460");
int t_080de460(char *p)
{
    return nvvb_f3((NvVb *)(p - 8));
}

int t_080de480(char *p) __asm__("FUN_080de480");
int t_080de480(char *p)
{
    return nvvb_f4((NvVb *)(p - 8));
}

int t_080de4a0(char *p) __asm__("FUN_080de4a0");
int t_080de4a0(char *p)
{
    return nvvb_f1c0(p - 8);
}

void d_080de4c0(void **p) __asm__("FUN_080de4c0");
void d_080de4c0(void **p)
{
    *p = &vt_d71c;
}

void d_080de4e0(void **p) __asm__("FUN_080de4e0");
void d_080de4e0(void **p)
{
    *p = &vt_d71c;
    _ZdlPv(p);
}

struct NvPair {
    int x0;
    int x4;
};

struct NvInt {
    int v;
};

struct NvFloat {
    float v;
};

struct NvQuad {
    int x0;
    int x4;
    int x8;
    int x12;
};

struct NvStr {
    char c0;
    int x4;
    int x8;
    int x12;
    int x16;
    char c20;
};

struct NvVReq {
    int x0;
    int x4;
    NvPair p8;
    NvInt x16;
    char pad20[0x414 - 20];
    NvFloat f414;
    NvQuad q418;
    NvStr s428;
    int x440;
    int x444;
    int width;
    int height;
    float aspect;
    float rate;
    int x458;
    int x45c;
    int x460;
    int x464;
};

void nvpair_ctor(NvPair *p) __asm__("FUN_080de660");
void nvint_ctor(NvInt *p) __asm__("FUN_080de6a0");
void nvfloat_ctor(NvFloat *p) __asm__("FUN_080de6e0");
void nvquad_ctor(NvQuad *p) __asm__("FUN_080de720");
void nvstr_ctor(NvStr *p) __asm__("FUN_080de760");

void nvvreq_ctor2(NvVReq *r) __asm__("FUN_080de500");
void nvvreq_ctor2(NvVReq *r)
{
    r->x0 = 0;
    r->x4 = 0;
    nvpair_ctor(&r->p8);
    nvint_ctor(&r->x16);
    nvfloat_ctor(&r->f414);
    nvquad_ctor(&r->q418);
    nvstr_ctor(&r->s428);
    r->x440 = 0;
    r->x444 = 0;
    r->width = 720;
    r->height = 480;
    r->aspect = 4.0f / 3.0f;
    r->rate = 29.97f;
    r->x458 = 0;
    r->x45c = 0;
    r->x460 = 0;
    r->x464 = 0;
}

void nvvreq_ctor(NvVReq *r) __asm__("FUN_080de5a0");
void nvvreq_ctor(NvVReq *r)
{
    r->x0 = 0;
    r->x4 = 0;
    nvpair_ctor(&r->p8);
    nvint_ctor(&r->x16);
    nvfloat_ctor(&r->f414);
    nvquad_ctor(&r->q418);
    nvstr_ctor(&r->s428);
    r->x440 = 0;
    r->x444 = 0;
    r->width = 720;
    r->height = 480;
    r->aspect = 4.0f / 3.0f;
    r->rate = 29.97f;
    r->x458 = 0;
    r->x45c = 0;
    r->x460 = 0;
    r->x464 = 0;
}

void nvpair_ctor2(NvPair *p) __asm__("FUN_080de640");
void nvpair_ctor2(NvPair *p)
{
    p->x0 = 0;
    p->x4 = 0;
}

void nvpair_ctor(NvPair *p) __asm__("FUN_080de660");
void nvpair_ctor(NvPair *p)
{
    p->x0 = 0;
    p->x4 = 0;
}

struct NvItf;
struct NvItfVt {
    char pad[72];
    int (*f18)(NvItf *o);
    void *v19;
    void *v20;
    int (*f21)(NvItf *o);
};
struct NvItf {
    NvItfVt *vt;
};

void nvint_ctor2(NvInt *p) __asm__("FUN_080de680");
void nvint_ctor2(NvInt *p)
{
    p->v = 0;
}

void nvint_ctor(NvInt *p) __asm__("FUN_080de6a0");
void nvint_ctor(NvInt *p)
{
    p->v = 0;
}

void nvfloat_ctor2(NvFloat *p) __asm__("FUN_080de6c0");
void nvfloat_ctor2(NvFloat *p)
{
    p->v = 0.0f;
}

void nvfloat_ctor(NvFloat *p) __asm__("FUN_080de6e0");
void nvfloat_ctor(NvFloat *p)
{
    p->v = 0.0f;
}

void nvquad_ctor2(NvQuad *p) __asm__("FUN_080de700");
void nvquad_ctor2(NvQuad *p)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0;
    p->x12 = 0;
}

void nvquad_ctor(NvQuad *p) __asm__("FUN_080de720");
void nvquad_ctor(NvQuad *p)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0;
    p->x12 = 0;
}

void nvstr_ctor2(NvStr *p) __asm__("FUN_080de740");
void nvstr_ctor2(NvStr *p)
{
    p->c0 = 0;
    p->x4 = 0;
    p->x8 = 0;
    p->x12 = 0;
    p->x16 = 0;
    p->c20 = 0;
}

void nvstr_ctor(NvStr *p) __asm__("FUN_080de760");
void nvstr_ctor(NvStr *p)
{
    p->c0 = 0;
    p->x4 = 0;
    p->x8 = 0;
    p->x12 = 0;
    p->x16 = 0;
    p->c20 = 0;
}

struct NvRect {
    int x0;
    int x4;
};

struct NvHolder {
    int x0;
    int x4;
    int x8;
    int x12;
    NvObj *obj;
    NvRect rect;
};

static inline void rect_init(NvRect *r)
{
    r->x0 = 0;
    r->x4 = 0;
}

void nvholder_ctor2(NvHolder *h) __asm__("FUN_080de780");
void nvholder_ctor2(NvHolder *h)
{
    h->obj = 0;
    rect_init(&h->rect);
}

void nvholder_ctor(NvHolder *h) __asm__("FUN_080de7a0");
void nvholder_ctor(NvHolder *h)
{
    h->obj = 0;
    rect_init(&h->rect);
}

void nvholder_dtor2(NvHolder *h) __asm__("FUN_080de7c0");
void nvholder_dtor2(NvHolder *h)
{
    if (h->obj) {
        h->obj->vt->release(h->obj);
        h->obj = 0;
    }
}

void nvholder_dtor(NvHolder *h) __asm__("FUN_080de800");
void nvholder_dtor(NvHolder *h)
{
    if (h->obj) {
        h->obj->vt->release(h->obj);
        h->obj = 0;
    }
}

int nvset2(int *p, int a, int b) __asm__("FUN_080de840");
int nvset2(int *p, int a, int b)
{
    p[0] = a;
    p[1] = b;
    return 0;
}

int nvset3(int *p, int a, int b, int c) __asm__("FUN_080de860");
int nvset3(int *p, int a, int b, int c)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    return 0;
}

int nvholder_close(NvHolder *h) __asm__("FUN_080de880");
int nvholder_close(NvHolder *h)
{
    if (!h->obj)
        return 0;
    int r = h->obj->vt->f5(h->obj);
    if (r != 0)
        return r;
    h->obj->vt->release(h->obj);
    h->obj = 0;
    return 0;
}

int nvholder_now(NvHolder *h) __asm__("FUN_080de8c0");
int nvholder_now(NvHolder *h)
{
    if (h->obj)
        return ((int (*)(NvObj *))h->obj->vt->now)(h->obj);
    return 0;
}

int nvholder_f7(NvHolder *h) __asm__("FUN_080de900");
int nvholder_f7(NvHolder *h)
{
    if (h->obj)
        return h->obj->vt->f7(h->obj);
    return 0;
}

int nvholder_f18(NvHolder *h) __asm__("FUN_080de940");
int nvholder_f18(NvHolder *h)
{
    if (h->obj) {
        NvItf *i = (NvItf *)((char *)h->obj + 8);
        return i->vt->f18(i);
    }
    return 0;
}

int nvholder_f21(NvHolder *h) __asm__("FUN_080de980");
int nvholder_f21(NvHolder *h)
{
    if (h->obj) {
        NvItf *i = (NvItf *)((char *)h->obj + 8);
        return i->vt->f21(i);
    }
    return 0;
}

int nvholder_set_rect(NvHolder *h, NvRect *r) __asm__("FUN_080de9c0");
int nvholder_set_rect(NvHolder *h, NvRect *r)
{
    h->rect = *r;
    if (h->obj)
        return h->obj->vt->f10(h->obj, r);
    return 0;
}

extern const char s_size_zero[] __asm__("s_082ad758");
extern const char s_configure[] __asm__("s_082ad74c");

int nvholder_check(NvHolder *h, int fmt) __asm__("FUN_080dec20");

int nvholder_configure(NvHolder *h, NvVReq *r) __asm__("FUN_080dea00");
int nvholder_configure(NvHolder *h, NvVReq *r)
{
    if (r->width == 0 || r->height == 0) {
        nv_trace_print(nv_trace_get(), 1, s_size_zero, s_configure);
        return 0x80000018;
    }
    int err = nvholder_check(h, r->x440);
    if (err < 0)
        return err;
    return h->obj->vt->f8(h->obj, r);
}

int nvholder_f9(NvHolder *h) __asm__("FUN_080deae0");
int nvholder_f9(NvHolder *h)
{
    if (h->obj)
        return h->obj->vt->f9(h->obj);
    return 0;
}

/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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

struct CNvClockSourceNVMA {
    CNvClockSourceNVMA(void *src);
    void *vt;
    int m[3];
};

__asm__(".set _ZN18CNvClockSourceNVMAC1EPv, FUN_080a0620");

struct nv_size {
    int w;
    int h;
};

struct nv_cap {
    char pad0[0x20c];
    CNvClockSourceNVMA *clock;
    void *vip;
    int lines;
    int pad218;
    int color;
    int pad220[2];
    int dirty;
    int surf;
    int pad230;
    int x234;
    char pad238[0x240 - 0x238];
    int port;
    int port_ok;
    char pad248[0x288 - 0x248];
    void *nvma;
    char pad28c[0x2bc - 0x28c];
    int fill_surf;
    int rects[4][2];
    char pad2e0[0];
    nv_size size;
    char pad2e8[0x394 - 0x2e8];
    char reset[0x3bc - 0x394];
    nedl_notifier ntf;
    char pad3f4[0x42c - 0x3f4];
    nv_size size_b;
    char pad434[0x47c - 0x434];
    nv_size size_a;
    char pad484[0x4f8 - 0x484];
    int x4f8;
    char pad4fc[0x530 - 0x4fc];
    int clear;
};

int nedl_nvma_init(nv_cap *self) __asm__("FUN_0809abc0");
int nedl_output_create(nv_cap *self) __asm__("FUN_0809ae40");
int nedl_surfaces_create(nv_cap *self) __asm__("FUN_0809af60");
int nedl_subpic_create(nv_cap *self) __asm__("FUN_0809b2e0");
int nv_port_setup(nv_cap *self) __asm__("FUN_0809b1a0");
int nv_port_alloc(nv_cap *self) __asm__("FUN_0809b4a0");
int nv_rect_reset(void *p) throw() __asm__("FUN_080a0ca0");
int nv_surf_pitch(nv_cap *self, int a) throw() __asm__("FUN_0809e240");
int nv_surf_lines(nv_cap *self, int a) throw() __asm__("FUN_0809e3a0");
int nv_surf_fill(int s, int a, int b, int c, int d) __asm__("FUN_08149f40");

int nv_capture_open(nv_cap *self, nedl_msg *m) __asm__("FUN_0809b9a0");

static inline bool nv_failed(int r)
{
    return r < 0;
}

int nv_capture_open(nv_cap *self, nedl_msg *m)
{
    nedl_notifier *n = &self->ntf;
    if (n->obj && n->id != -1)
        n->obj->vt->notify(n->obj, n->id, 1);
    self->size.w = m->arg[3];
    self->size.h = m->arg[4];
    (&self->size_b.w)[0] = (&self->size_a.w)[0] = self->size.w;
    self->size_b.h = (&self->size_a.w)[1] = self->size.h;
    self->x234 = 0;
    int r = nedl_nvma_init(self);
    *m->result = r;
    if (nv_failed(r))
        return 0;
    self->clock = new CNvClockSourceNVMA(self->nvma);
    r = nedl_output_create(self);
    *m->result = r;
    if (nv_failed(r))
        return 0;
    r = nedl_surfaces_create(self);
    *m->result = r;
    if (nv_failed(r))
        return 0;
    r = nedl_subpic_create(self);
    *m->result = r;
    if (nv_failed(r))
        return 0;
    r = nv_port_setup(self);
    *m->result = r;
    if (nv_failed(r))
        return 0;
    r = nv_port_alloc(self);
    *m->result = r;
    if (nv_failed(r))
        return 0;
    self->port = 0;
    self->port_ok = 1;
    for (unsigned int i = 0; i < 4; i++) {
        self->rects[i][0] = 0;
        self->rects[i][1] = 0;
    }
    nv_rect_reset(self->reset);
    if (self->clear) {
        nv_surf_fill(self->fill_surf, 0, nv_surf_pitch(self, self->surf), self->color,
                     self->lines * nv_surf_lines(self, self->surf));
        self->clear = 0;
        self->dirty = 1;
        self->x4f8 = 0;
    }
    return 0;
}

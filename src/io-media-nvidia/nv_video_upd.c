/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct nv_rect {
    int x;
    int y;
    int w;
    int h;
};

struct nv_video_cfg {
    int mode;
    int std;
    int src_auto;
    struct nv_rect src;
    int dst_auto;
    struct nv_rect dst;
    int native_w;
    int native_h;
    int disp_w;
    int disp_h;
    float aspect;
    float rate;
    int r72;
    int r76;
};

struct nv_video_upd {
    int has_std;
    int std;
    int r8;
    int custom;
    int has_src_auto;
    int src_auto;
    int has_dst_auto;
    int dst_auto;
    int has_src;
    struct nv_rect src;
    int has_dst;
    struct nv_rect dst;
};

int nv_video_cfg_update(struct nv_video_cfg *c, const struct nv_video_upd *u) __asm__("FUN_080a2d20");

struct nv_vobj {
    const void *vt;
};

extern const void *nv_vt_a[] __asm__("d_082a5bf4");
extern const void *nv_vt_b[] __asm__("d_082a5bdc");

void _ZdlPv(void *p);

void nv_vobj_a_dtor(struct nv_vobj *o) __asm__("FUN_080a2de0");
void nv_vobj_a_ddtor(struct nv_vobj *o) __asm__("FUN_080a2e00");
void nv_vobj_b_dtor(struct nv_vobj *o) __asm__("FUN_080a2e20");
void nv_vobj_b_ddtor(struct nv_vobj *o) __asm__("FUN_080a2e40");

int nv_video_cfg_update(struct nv_video_cfg *c, const struct nv_video_upd *u)
{
    if (u->has_std) {
        int custom = u->custom;
        int std = u->std;
        c->std = std;
        if (!custom) {
            c->native_w = 720;
            c->native_h = std == 1 ? 576 : 480;
        }
    }
    if (u->has_src_auto) {
        int v = u->src_auto;
        c->src_auto = v;
        if (v) {
            struct nv_rect *r;
            if (!c->mode) {
                c->native_w = 720;
                c->native_h = c->std == 1 ? 576 : 480;
            }
            {
                int w = c->native_w, h = c->native_h;
                r = &c->src;
                r->x = 0;
                r->y = 0;
                r->w = w;
                r->h = h;
            }
        }
    }
    if (u->has_dst_auto) {
        int v = u->dst_auto;
        c->dst_auto = v;
        if (v) {
            int w = c->disp_w, h = c->disp_h;
            struct nv_rect *r = &c->dst;
            r->x = 0;
            r->y = 0;
            r->w = w;
            r->h = h;
        }
    }
    if (u->has_src)
        c->src = u->src;
    if (u->has_dst)
        c->dst = u->dst;
    return 0;
}

void nv_vobj_a_dtor(struct nv_vobj *o)
{
    o->vt = nv_vt_a;
}

void nv_vobj_a_ddtor(struct nv_vobj *o)
{
    o->vt = nv_vt_a;
    _ZdlPv(o);
}

void nv_vobj_b_dtor(struct nv_vobj *o)
{
    o->vt = nv_vt_b;
}

void nv_vobj_b_ddtor(struct nv_vobj *o)
{
    o->vt = nv_vt_b;
    _ZdlPv(o);
}

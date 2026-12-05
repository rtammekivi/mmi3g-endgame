/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fforce-addr */
/* asmtree-syms: memcmp=0x08045828 */
extern "C" int memcmp(const void *a, const void *b, unsigned n);

struct gs_info {
    int on;
    unsigned int pts;
    int v[5];
};

struct gs_ops {
    void (*set)(void *ctx, gs_info *i);
    void (*done)(void *ctx);
};

struct gs_ent {
    unsigned char on;
    char pad1[2];
    unsigned char seq;
    char pad4[8];
    unsigned int pts;
    int end;
    char pad20[0x6860 - 20];
};

struct gs_render {
    void *ctx;
    gs_ops *ops;
    char pad8[0x98 - 8];
    int lock;
    char pad9c[0xa8 - 0x9c];
    unsigned int flags;
    char padac[0xb1 - 0xac];
    unsigned char seq;
    char padb2[0x108 - 0xb2];
    gs_ent ent[1];
};

struct gs_ctl {
    char pad0[0x3d8];
    int hold;
};

struct gs_render_st {
    char pad0[0x34414];
    long on;
    gs_info info;
    char pad34434[0x34484 - 0x34434];
    long busy;
    char pad34488[0x344dc - 0x34488];
    gs_ctl *show;
};

#define ST(r) ((gs_render_st *)(r))

void gs_mutex_lock(int m) __asm__("FUN_0824bb60");
void gs_mutex_unlock(int m) __asm__("FUN_0824bba0");
void gs_ent_show(gs_render *r, gs_ent *e) __asm__("FUN_0825a760");

int gs_render_set_info(gs_render *r, gs_info *i) __asm__("FUN_081ef8e0");
int gs_render_set_info(gs_render *r, gs_info *i)
{
    if (!r)
        return 0x10000;
    if (!r->flags)
        return 0;
    r->seq++;
    if (!r->seq)
        r->seq++;
    int k;
    int on = i->v[0] != 0;
    i->on = on;
    if (!memcmp(&ST(r)->info, i, sizeof(gs_info)) && on == ST(r)->on)
        return 0;
    ST(r)->busy = 1;
    gs_mutex_lock(r->lock);
    ST(r)->info = *i;
    ST(r)->on = on;
    if (r->flags & 0x100) {
        r->ops->set(r->ctx, i);
        for (k = 0; k < 8; k++)
            r->ent[k].seq = r->seq;
    } else {
        for (k = 0; k < 8; k++) {
            if (r->ent[k].on && ST(r)->show) {
                if (r->ent[k].end == -1 && ST(r)->info.pts > r->ent[k].pts && !ST(r)->show->hold)
                    ST(r)->info.pts = r->ent[k].pts;
                if (!(ST(r)->info.pts > r->ent[k].pts))
                    gs_ent_show(r, &r->ent[k]);
            }
        }
    }
    ST(r)->busy = 0;
    gs_mutex_unlock(r->lock);
    r->ops->done(r->ctx);
    return 0;
}

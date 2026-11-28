/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hg_ent {
    char pad0;
    unsigned char shown;
    char pad2;
    unsigned char alpha;
    char pad4[12 - 4];
    int a;
    int b;
    char pad20[40 - 20];
    long id;
    int t;
};

struct hg_cb {
    char pad0[8];
    void (*shown)(void *ctx, int a, int b);
};

struct hg_r {
    void *ctx;
    hg_cb *cb;
    char pad8[16 - 8];
    int t;
    char pad20[156 - 20];
    int lock;
    char pada0[0xb1 - 160];
    unsigned char alpha;
    char padb2[0x108 - 0xb2];
    hg_ent hl;
    char pad[0x34478 - 0x108 - sizeof(hg_ent)];
    int id;
};

void hg_render_ent(hg_r *r, hg_ent *e) __asm__("FUN_081f1aa0");
void hg_ent_hide(hg_r *r, int id) __asm__("FUN_081f1e00");
void hg_mutex_lock(int m) __asm__("FUN_0824bb60");
void hg_mutex_unlock(int m) __asm__("FUN_0824bba0");

void hg_ent_show(hg_r *r, hg_ent *e) __asm__("FUN_0825a760");
void hg_ent_show(hg_r *r, hg_ent *e)
{
    hg_render_ent(r, e);
    e->alpha = r->alpha;
    if (e == &r->hl)
        hg_mutex_lock(r->lock);
    if (e->shown)
        hg_ent_hide(r, e->id);
    e->shown = 1;
    int t = r->t;
    e->id = r->id;
    e->t = t;
    int a = e->a;
    int b = e->b;
    if (e == &r->hl)
        hg_mutex_unlock(r->lock);
    if (r->cb->shown)
        r->cb->shown(r->ctx, a, b);
}

/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fshort-enums */
enum E10a { E10a_m = 255 };

struct gf_ent {
    char pad0[12];
    unsigned start;
    char pad16[20 - 16];
    unsigned short x;
    unsigned short y;
    char pad24[28 - 24];
    unsigned short w;
    unsigned short h;
    char pad32[104 - 32];
    void *next;
};

struct gf_r;

typedef void (*gf_draw_fn)(gf_r *r, gf_ent *e);
typedef void (*gf_blit_fn)(gf_r *r, gf_ent *e, unsigned *pal, int a, int b, int x, int y, int w, int h);

struct gf_rsub {
    char pad0[44];
    int mode;
};

struct gf_rect {
    char pad0[20];
    unsigned x0;
    unsigned x1;
    unsigned y0;
    unsigned y1;
};

struct gf_r {
    char pad0[16];
    void *buf;
    short w;
    short h;
    short stride;
    char pad26[124 - 26];
    gf_rsub sub;
    char pad172[0x34414 - 172];
    int hl_on;
    char pad34418[0x3441c - 0x34418];
    unsigned hl_start;
    char pad34420[0x34434 - 0x34420];
    int n;
    char pad34438[0x34440 - 0x34438];
    void *ptrs[9];
    unsigned char used[9];
    char pad3446d[0x34474 - 0x3446d];
    int cur;
    int last;
    gf_rect hl;
    unsigned d[4];
    unsigned d2[4];
    char pad344c0[0x344f0 - 0x344c0];
    gf_draw_fn f0;
    gf_draw_fn f1;
    gf_draw_fn f2;
    void *f3;
    gf_blit_fn blit;
};

void gf_msleep(int ms) __asm__("FUN_0824ba40");
int gf_hl_skip(gf_r *r, gf_ent *e) __asm__("FUN_08259a20");
void gf_render_area(gf_r *r, gf_ent *e, short *rect) __asm__("FUN_0825a2e0");
void gf_render_next(gf_r *r, gf_ent *e) __asm__("FUN_081f0ca0");

void gf_render_ent(gf_r *r, gf_ent *e) __asm__("FUN_081f1aa0");
void gf_render_ent(gf_r *r, gf_ent *e)
{
    __typeof__(r) r_h = r;
    gf_rsub *s = &r_h->sub;
    if (s->mode & 4)
        { return; }
    int i = 0;
    while (r->used[r->cur]) {
        if (++r->cur >= r->n)
            { r->cur = 0; }
        if (++i >= r->n)
            { gf_msleep(1); }
    }
    r->last = r->cur;
    { register int k_o __asm__("r1") = (int)&((__typeof__(*r) *)0)->w;
    (*(__typeof__(r->w) *)((char *)r + k_o)) = 720;
    }
    *(enum E10a *)&(r->used[r->last]) = (enum E10a)(1);
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    { register int k_o __asm__("r1") = (int)&((__typeof__(*r) *)0)->h;
    { register int k_o __asm__("r6") = (int)&((__typeof__(*r) *)0)->h;
    { register int k_o __asm__("r1") = (int)&((__typeof__(*r) *)0)->h;
    (*(__typeof__((*(__typeof__((*(__typeof__(r->h) *)((char *)r + k_o))) *)((char *)r + k_o))) *)((char *)r + k_o)) = 576;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    }
    }
    }
    r->stride = 720;
    __asm__ volatile ("" : : "r" (r));
    if (s->mode & 16)
        { r->stride = 1440; }
    else if (s->mode & 40)
        { r->stride = 2880; }
    r->buf = r->ptrs[r->last];
    if (++r->cur >= r->n)
        { r->cur = 0; }
    if (s->mode & 4) {
        gf_render_area(r, e, &r->h);
        __asm__ volatile ("" : : "r" (e));
        return;
    }
    if (s->mode & 0x200) {
        r->f1(r, e);
        r->blit(r, e, r->d, 0, 0, 0, 0, e->w, e->h);
        if (r->hl_on && r->hl_start <= e->start && !gf_hl_skip(r, e)) {
            r->f2(r, e);
            r->blit(r, e, r->d2, r->hl.x0 - e->x, r->hl.y0 - e->y, r->hl.x0 - e->x, r->hl.y0 - e->y, r->hl.x1 - r->hl.x0 + 1,
                    r->hl.y1 - r->hl.y0 + 1);
        }
    } else {
        r->f0(r, e);
        r->f1(r, e);
        r->blit(r, e, r->d, 0, 0, e->x, e->y, e->w, e->h);
        if (r->hl_on && r->hl_start <= e->start && !gf_hl_skip(r, e)) {
            r->f2(r, e);
            r->blit(r, e, r->d2, r->hl.x0 - e->x, r->hl.y0 - e->y, r->hl.x0, r->hl.y0, r->hl.x1 - r->hl.x0 + 1, r->hl.y1 - r->hl.y0 + 1);
        }
    }
    if (e->next)
        { gf_render_next(r, e); }
}

void gf_ent_hide(gf_r *r, int id) __asm__("FUN_081f1e00");

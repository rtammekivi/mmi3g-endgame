/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned n);

struct ge_rsub {
    int x0;
    int x4;
    int x8;
    int x12;
    int pal_dirty;
    int x20;
    int x24;
    int lock1;
    int lock2;
    int x36;
    int enable;
    int mode;
    int state;
    short x52;
    unsigned short pos;
    int x56;
    int pts;
};

struct ge_ent {
    unsigned char used;
    unsigned char shown;
    char pad2[40 - 2];
    int id;
    char pad44[0x6860 - 44];
};

struct ge_cur {
    int x0;
    long x4;
    long x8;
    int x12;
    long pts;
};

struct ge_render {
    int a;
    int b;
    unsigned char *data;
    char pad12[32 - 12];
    int x32;
    int stop;
    int x40;
    unsigned char pal[48];
    char pad92[124 - 92];
    ge_rsub sub;
    void *buf;
    int xc0;
    void *bufs[8];
    char pade4[0x108 - 0xe4];
    ge_ent ents[8];
    char pad34408[0x34434 - 0x34408];
    int n;
    int cnt;
    int size;
    void *ptrs[9];
    unsigned char used[9];
    char pad3446d[0x34474 - 0x3446d];
    int x34474;
    int x34478;
    ge_cur cur;
    char pad34490[0x344d8 - 0x34490];
    int vmode;
    int x344dc;
    char pad344e0[0x344f0 - 0x344e0];
    void *f0;
    void *f1;
    void *f2;
    void *f3;
    void *f4;
};

void *ge_malloc(unsigned n) __asm__("FUN_0816fee0");
void ge_free(void *p) __asm__("FUN_0816ff20");
void ge_mutex_lock(int m) __asm__("FUN_0824bb60");
void ge_mutex_unlock(int m) __asm__("FUN_0824bba0");
void ge_render_fini(ge_render *r) __asm__("FUN_0825a860");
void ge_ent_hide(ge_render *r, int id) __asm__("FUN_081f1e00");
int ge_render_reset(ge_render *r) __asm__("FUN_081ef560");

void ge_fill_a0(void) __asm__("FUN_08259ac0");
void ge_fill_a1(void) __asm__("ge_fill_a1");
void ge_fill_a2(void) __asm__("FUN_081f1540");
void ge_fill_a3(void) __asm__("FUN_081f1760");
void ge_fill_a4(void) __asm__("FUN_08259e80");
void ge_fill_b0(void) __asm__("FUN_08259d40");
void ge_fill_b1(void) __asm__("ge_fill_b1");
void ge_fill_b2(void) __asm__("FUN_081f1580");
void ge_fill_b3(void) __asm__("FUN_081f17c0");
void ge_fill_b4(void) __asm__("FUN_0825a160");
void ge_fill_c0(void) __asm__("FUN_08259c00");
void ge_fill_c1(void) __asm__("FUN_081f1400");
void ge_fill_c2(void) __asm__("FUN_081f1600");
void ge_fill_c3(void) __asm__("FUN_081f18a0");
void ge_fill_c4(void) __asm__("FUN_08259fe0");
void ge_fill_d1(void) __asm__("FUN_081f1480");
void ge_fill_d2(void) __asm__("FUN_081f1680");
void ge_fill_d3(void) __asm__("FUN_081f19a0");
void ge_fill_e1(void) __asm__("ge_fill_e1");
void ge_fill_e2(void) __asm__("FUN_081f1500");
void ge_fill_e3(void) __asm__("FUN_081f1700");
__asm__(".set ge_fill_e1, FUN_081f1200 + 0x120\n\t.set ge_fill_a1, FUN_081f1200 + 0x160\n\t.set ge_fill_b1, FUN_081f1200 + 0x1a0");

int ge_render_reset(ge_render *r)
{
    int i;

    if (!r)
        return 0x10000;
    ge_rsub *s = &r->sub;
    ge_mutex_lock(s->lock1);
    ge_mutex_lock(s->lock2);
    for (i = 0; i < 8; i++)
        if (r->ents[i].used && r->ents[i].shown)
            ge_ent_hide(r, r->ents[i].id);
    memset(r->ents, 0, sizeof(r->ents));
    for (i = 0; i < 9; i++)
        r->used[i] = 0;
    r->stop = 0;
    ge_cur *c = &r->cur;
    c->x8 = 0;
    c->pts = 0;
    c->x4 = 0;
    s->x24 = 1;
    s->state = 0;
    ge_mutex_unlock(s->lock2);
    ge_mutex_unlock(s->lock1);
    return 0;
}

int ge_render_mode(ge_render *r, int mode) __asm__("FUN_081ef660");
int ge_render_mode(ge_render *r, int mode)
{
    if (!r)
        return 0x10000;
    ge_rsub *s = &r->sub;
    s->mode = mode;
    if (!mode) {
        ge_render_fini(r);
    } else {
        int size = 0x65400;
        if (mode & 16)
            size = 0xca800;
        else if (mode & 40)
            size = 0x195000;
        if (size != r->size) {
            ge_render_fini(r);
            r->size = size;
        }
        if (!r->cnt) {
            for (int i = 0; i <= 8; i++) {
                r->ptrs[i] = ge_malloc(r->size);
                if (!r->ptrs[i])
                    break;
                r->cnt++;
            }
        }
        r->n = r->cnt;
    }
    if (s->mode & 2) {
        r->f0 = (void *)ge_fill_a0;
        r->f1 = (void *)ge_fill_a1;
        r->f2 = (void *)ge_fill_a2;
        r->f3 = (void *)ge_fill_a3;
        r->f4 = (void *)ge_fill_a4;
    } else if (s->mode & 8) {
        r->f0 = (void *)ge_fill_b0;
        r->f1 = (void *)ge_fill_b1;
        r->f2 = (void *)ge_fill_b2;
        r->f3 = (void *)ge_fill_b3;
        r->f4 = (void *)ge_fill_b4;
    } else if (s->mode & 16) {
        r->f0 = (void *)ge_fill_c0;
        r->f1 = (void *)ge_fill_c1;
        r->f2 = (void *)ge_fill_c2;
        r->f3 = (void *)ge_fill_c3;
        r->f4 = (void *)ge_fill_c4;
    } else if (s->mode & 32) {
        r->f0 = (void *)ge_fill_b0;
        r->f1 = (void *)ge_fill_d1;
        r->f2 = (void *)ge_fill_d2;
        r->f3 = (void *)ge_fill_d3;
        r->f4 = (void *)ge_fill_b4;
    } else {
        r->f0 = (void *)ge_fill_a0;
        r->f1 = (void *)ge_fill_e1;
        r->f2 = (void *)ge_fill_e2;
        r->f3 = (void *)ge_fill_e3;
        r->f4 = (void *)ge_fill_a4;
    }
    r->x34474 = 0;
    r->x32 = 0;
    return 0;
}

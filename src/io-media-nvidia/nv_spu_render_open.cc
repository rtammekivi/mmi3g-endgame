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
    char *lock1;
    char *lock2;
    char *x36;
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

struct ge_render {
    void *a;
    void *b;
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
    int x3447c;
    int x34480;
    int x34484;
    int x34488;
    int pts;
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

ge_render *ge_render_open(void *a, void *b, char *lock1, char *lock2, char *x36, int x344dc) __asm__("FUN_081ef460");
ge_render *ge_render_open(void *a, void *b, char *lock1, char *lock2, char *x36, const int x344dc)
{
    ge_render *r = (ge_render *)ge_malloc(sizeof(ge_render));
    if (!r)
        return 0;
    ge_rsub *s = &r->sub;
    r->a = a;
    r->b = b;
    s->lock1 = lock1;
    s->lock2 = lock2;
    s->x36 = x36;
    r->x344dc = x344dc;
    s->mode = 0;
    s->state = 0;
    r->buf = ge_malloc(0xcfe4);
    if (!r->buf)
        goto fail;
    for (int i = 0;; ) {
        r->bufs[i] = ge_malloc(0x19500);
        if (!r->bufs[i]) {
            for (int j = 0; j < i; j++) {
                ge_free(r->bufs[j]);
                r->bufs[j] = 0;
            }
            s->state = 5;
            return r;
        }
        i++;
        register int k __asm__ ("r5") = 7;
        if (i > k)
            break;
    }
    ge_render_reset(r);
    return r;
fail:
    s->state = 5;
    return r;
}

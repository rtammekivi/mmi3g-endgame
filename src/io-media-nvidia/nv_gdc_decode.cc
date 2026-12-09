/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-force-mem */

struct he_frame {
    unsigned char y[0x220];
    unsigned char c[0xcf0 - 0x220];
    unsigned mask;
    char pad_cf4[4];
    unsigned char *py;
    unsigned char *pu;
    unsigned char *pv;
    char pad_d04[0xec4 - 0xd04];
    int ystride;
    int cstride;
    int type;
};

struct he_job {
    int x;
    void *a;
    void *b;
    he_frame *c;
};

struct he_entry {
    char pad[0x2fc];
    he_job j;
};

struct he_queue {
    int n;
    he_entry *buf;
    void *a;
    void *b;
    he_frame *c;
};

struct he_gdc {
    void *vt;
    unsigned f4;
    unsigned f8;
    char pad0c[0x33c - 12];
    he_queue q;
};

void he_gdc_frame_i(he_gdc *g) __asm__("FUN_08252e60");
void he_gdc_frame_p(he_gdc *g) __asm__("FUN_08252f20");
void he_gdc_frame_b(he_gdc *g) __asm__("FUN_08253500");
void he_gdc_frame_bf(he_gdc *g) __asm__("FUN_08253c40");
void he_gdc_frame_d(he_gdc *g) __asm__("FUN_082541c0");
void he_gdc_flush(he_gdc *g) __asm__("FUN_082555a0");
void he_gdc_decode(he_gdc *g, int x, void *a, void *b, he_frame *c) __asm__("FUN_08252d00");

void he_gdc_decode(he_gdc *g, int x, void *a, void *b, he_frame *c)
{
    if (g->q.n && c->type != 3) {
        he_job *e = &g->q.buf[g->q.n++].j;
        e->a = a;
        e->b = b;
        e->c = c;
        return;
    }
    g->q.a = a;
    g->q.b = b;
    g->q.c = c;
    switch (c->type) {
    case 0:
        he_gdc_frame_i(g);
        break;
    case 1:
        he_gdc_frame_p(g);
        break;
    case 2:
        if (*(unsigned short *)a & 16)
            he_gdc_frame_bf(g);
        else
            he_gdc_frame_b(g);
        break;
    case 3:
        if ((g->f4 & g->q.c->mask) || (g->f8 & g->q.c->mask)) {
            he_gdc_flush(g);
            int n = g->q.n;
            he_job *e = &g->q.buf[n].j;
            g->q.n = ++n;
            e->a = a;
            e->b = b;
            e->c = c;
            __asm__ volatile ("" : : "r"(n));
            return;
        }
        he_gdc_frame_d(g);
        break;
    }
}
